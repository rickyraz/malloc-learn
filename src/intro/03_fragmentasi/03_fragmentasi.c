// 03_fragmentasi.c
// Konsep: external fragmentation -- banyak kamar kosong kecil tersebar,
// walau totalnya cukup, tidak ada satu kamar besar yang cukup untuk request baru
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h> // untuk mallinfo2()

// Fungsi bantu: cetak ringkasan statistik heap saat ini
void cetak_status(const char *label) {
    // mallinfo2() mengembalikan snapshot kondisi allocator SAAT INI
    struct mallinfo2 mi = mallinfo2();
    printf("--- %s ---\n", label);
    printf("Total arena (heap)   : %zu byte\n", mi.arena);
    printf("Dipakai (uordblks)    : %zu byte\n", mi.uordblks);
    printf("Bebas (fordblks)      : %zu byte\n", mi.fordblks);
    printf("Jumlah chunk bebas    : %zu\n\n", (size_t)mi.ordblks);
}

int main() {
    #define JUMLAH 1000
    void *kamar[JUMLAH]; // array untuk menyimpan 1000 pointer (kamar)

    cetak_status("Sebelum alokasi apa pun");

    // Langkah 1: minta 1000 kamar kecil sekaligus (64 byte tiap kamar)
    for (int i = 0; i < JUMLAH; i++) {
        kamar[i] = malloc(64); // minta kamar 64 byte
        if (kamar[i] == NULL) {
            printf("Gagal alokasi ke-%d\n", i);
            return 1;
        }
    }
    cetak_status("Setelah 1000 kamar dialokasikan (semua dihuni)");

    // Langkah 2: free SELANG-SELING (indeks genap saja)
    // Ini SENGAJA membuat pola: [kosong][dihuni][kosong][dihuni]...
    // Pola inilah yang memicu EXTERNAL FRAGMENTATION
    for (int i = 0; i < JUMLAH; i += 2) {
        free(kamar[i]);
        kamar[i] = NULL; // tandai sudah di-free, hindari pakai ulang tak sengaja
    }
    cetak_status("Setelah free() separuh (pola selang-seling)");

    // Coba minta SATU kamar besar (lebih besar dari kamar kecil mana pun
    // yang sudah dikosongkan). Allocator TIDAK BISA pakai gabungan kamar
    // kosong yang terpisah-pisah itu untuk satu permintaan besar ini --
    // dia harus minta wilayah baru dari OS, walau total memori bebas
    // sebenarnya banyak.
    void *butuh_besar = malloc(100000); // minta 100KB
    if (butuh_besar != NULL) {
        printf("Berhasil alokasi 100KB baru (allocator minta wilayah baru ke OS,\n");
        printf("bukan menyusun ulang kamar-kamar kecil yang sudah kosong)\n\n");
        free(butuh_besar);
    }

    // Bersihkan sisa kamar yang masih dihuni (indeks ganjil)
    for (int i = 1; i < JUMLAH; i += 2) {
        free(kamar[i]);
    }
    cetak_status("Setelah semua kamar dibersihkan");
    
    // heap total masih 212992
    // yang masih dipakai allocator/internal bookkeeping cuma sekitar 2256
    // sisanya 210736 itu sudah bebas, tapi masih ditahan glibc, belum dikembalikan ke OS

    //Soal Jumlah chunk bebas juga jangan terlalu diartikan harfiah sebagai “semua blok kosong kelihatan satu-satu”, karena:
    // glibc punya tcache, bins, top chunk
    // mallinfo2() itu statistik internal, bukan peta memori yang super intuitif

    // free() bukan berarti memori langsung hilang dari proses.
    // free() cuma bilang: “chunk ini boleh dipakai lagi oleh malloc berikutnya.”

    return 0;
}