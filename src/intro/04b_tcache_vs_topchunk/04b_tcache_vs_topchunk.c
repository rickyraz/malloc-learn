// 04b_tcache_vs_topchunk.c
// Konsep: membuktikan kenapa contoh 04 sebelumnya menunjukkan "alamat beda"
// -- karena TCACHE hanya mengembalikan slot kalau ukurannya PAS/cocok,
// bukan asal "cukup besar". Di sini kita uji 2 skenario berdampingan:
//   Skenario 1: request ukuran SAMA dengan kamar yang baru di-free
//   Skenario 2: request ukuran BEDA (lebih besar) dari kamar yang di-free
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Fungsi bantu supaya kode tidak diulang-ulang untuk tiap skenario
void uji_skenario(const char *judul, size_t ukuran_awal, size_t ukuran_request) {
    printf("===== %s =====\n", judul);
    printf("Kamar A/B/C dialokasikan dengan ukuran: %zu byte\n", ukuran_awal);
    printf("Request baru setelah free B & C       : %zu byte\n\n", ukuran_request);

    // Alokasikan 3 kamar berurutan dengan ukuran SAMA (ukuran_awal)
    void *kamar_A = malloc(ukuran_awal);
    void *kamar_B = malloc(ukuran_awal);
    void *kamar_C = malloc(ukuran_awal);

    if (!kamar_A || !kamar_B || !kamar_C) {
        printf("Alokasi awal gagal\n\n");
        return;
    }

    printf("Alamat Kamar A: %p\n", kamar_A);
    printf("Alamat Kamar B: %p\n", kamar_B);
    printf("Alamat Kamar C: %p\n\n", kamar_C);

    // Free B dan C -- keduanya MASUK TCACHE dengan "label ukuran"
    // sebesar chunk hasil pembulatan dari ukuran_awal
    free(kamar_B);
    free(kamar_C);
    printf("Kamar B & C di-free (masuk tcache dengan kelas ukuran %zu byte)\n\n",
           ukuran_awal);

    // Minta kamar baru dengan ukuran_request (BISA sama, BISA beda
    // dari ukuran_awal -- ini variabel yang membedakan dua skenario)
    void *kamar_baru = malloc(ukuran_request);
    if (kamar_baru == NULL) {
        printf("Alokasi baru gagal\n\n");
        free(kamar_A);
        return;
    }

    printf("Alamat Kamar Baru (request %zu byte): %p\n",
           ukuran_request, kamar_baru);

    // Bandingkan alamatnya dengan Kamar B (yang paling baru di-free,
    // jadi paling atas di linked-list tcache -- LIFO/stack behavior)
    if (kamar_baru == kamar_B) {
        printf("==> SAMA dengan Kamar B!\n");
        printf("    Tcache punya slot ukuran PAS, langsung dipakai ulang.\n\n");
    } else if (kamar_baru == kamar_C) {
        printf("==> SAMA dengan Kamar C!\n");
        printf("    (urutan LIFO tcache mengembalikan C, bukan B)\n\n");
    } else {
        printf("==> BEDA dari B maupun C.\n");
        printf("    Tcache tidak punya slot ukuran yang cocok,\n");
        printf("    allocator ambil dari sumber lain (top chunk/area baru).\n\n");
    }

    // Bersihkan
    free(kamar_A);
    free(kamar_baru);
    printf("\n");
}

int main() {
    // Skenario 1: ukuran request SAMA dengan kamar yang di-free
    // Ekspektasi: tcache punya slot PAS -> alamat kemungkinan besar SAMA
    uji_skenario("SKENARIO 1: Ukuran Request SAMA dengan A/B/C", 64, 64);

    // Skenario 2: ukuran request BEDA (lebih besar) dari kamar yang di-free
    // Ekspektasi: tcache TIDAK punya slot cocok -> alamat kemungkinan BEDA
    uji_skenario("SKENARIO 2: Ukuran Request BEDA (lebih besar)", 64, 120);

    printf("Kesimpulan: tcache bekerja seperti loker dengan ukuran TETAP --\n");
    printf("hanya dibuka kalau kunci (ukuran request) PAS dengan label loker.\n");
    printf("Kalau tidak pas, allocator harus cari sumber lain,\n");
    printf("walau total memori bebas sebenarnya cukup.\n");

    return 0;
}