// 04_prev_size_consolidation.c
// Konsep: melihat EFEK consolidation -- saat dua kamar kosong bersebelahan
// digabung, alamat & ukuran "kamar besar baru" bisa dipakai untuk request
// yang sebelumnya tidak akan cukup di kamar kecil mana pun
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Minta 3 kamar kecil berurutan (cenderung bersebelahan di heap
    // karena belum ada alokasi lain yang mengacak posisi)
    void *kamar_A = malloc(64); // Kamar A
    void *kamar_B = malloc(64); // Kamar B (di antara A dan C)
    void *kamar_C = malloc(64); // Kamar C

    if (!kamar_A || !kamar_B || !kamar_C) {
        printf("Alokasi awal gagal\n");
        return 1;
    }

    printf("Alamat Kamar A: %p\n", kamar_A);
    printf("Alamat Kamar B: %p\n", kamar_B);
    printf("Alamat Kamar C: %p\n\n", kamar_C);

    // Free Kamar B dan C (sengaja, supaya nanti bisa digabung)
    // Setelah ini: A dihuni, B kosong, C kosong -- B dan C bersebelahan
    free(kamar_B);
    free(kamar_C);
    printf("Kamar B dan C sudah di-free (sekarang kosong & bersebelahan)\n\n");

    // Sekarang minta kamar BARU yang ukurannya LEBIH BESAR dari satu
    // kamar kecil (64 byte), tapi MASIH CUKUP kalau B+C digabung jadi satu
    // Kalau consolidation bekerja, allocator akan memakai ulang area B+C
    // yang sudah digabung, BUKAN minta area baru dari OS
    void *kamar_besar = malloc(120); // butuh ruang lebih dari 1 kamar kecil

    if (kamar_besar == NULL) {
        printf("Alokasi gagal\n");
        return 1;
    }

    printf("Alamat Kamar Besar (hasil request 120 byte): %p\n", kamar_besar);

    // Bandingkan: kalau alamat kamar_besar SAMA DENGAN alamat kamar_B,
    // itu bukti kuat bahwa allocator memakai ulang area bekas B (yang
    // sudah digabung dengan C) untuk request baru ini -- inilah hasil
    // nyata dari consolidation yang kita bahas sebelumnya
    if (kamar_besar == kamar_B) {
        printf("==> Alamatnya SAMA dengan Kamar B lama!\n");
        printf("    Ini bukti consolidation: B+C digabung jadi 1 area,\n");
        printf("    lalu dipakai ulang untuk request yang lebih besar.\n");
    } else {
        printf("==> Alamat beda -- allocator memilih strategi lain\n");
        printf("    (mungkin lewat tcache/fastbin yang belum sempat gabung,\n");
        printf("    atau ambil dari top chunk / area lain)\n");
    }

    // Tulis sesuatu untuk pastikan area itu memang bisa dipakai penuh
    memset(kamar_besar, 'X', 120); // isi 120 byte dengan karakter 'X'
    printf("\nBerhasil menulis 120 byte penuh ke kamar besar tanpa error.\n");

    // Bersihkan
    free(kamar_A);
    free(kamar_besar);

    return 0;
}