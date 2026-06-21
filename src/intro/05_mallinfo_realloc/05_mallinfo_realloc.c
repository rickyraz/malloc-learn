// 05_mallinfo_realloc.c
// Konsep: menggabungkan semua yang sudah dibahas -- pantau statistik heap
// (mallinfo2), lalu lihat bagaimana realloc() berinteraksi dengan chunk
// yang sudah ada (kadang chunk diperbesar di tempat, kadang dipindah)
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>

int main() {
    // mallinfo2() (bukan mallinfo() yang sudah deprecated) memberi
    // snapshot statistik allocator memakai size_t (aman untuk heap besar)
    struct mallinfo2 sebelum = mallinfo2();
    printf("Sebelum alokasi -- dipakai: %zu byte, bebas: %zu byte\n",
           sebelum.uordblks, sebelum.fordblks);

    // Mulai dengan kamar kecil (10 elemen int)
    int *data = malloc(10 * sizeof(int)); // minta ruang utk 10 angka int
    if (data == NULL) {
        printf("Alokasi awal gagal\n");
        return 1;
    }

    // Isi dengan angka 0..9
    for (int i = 0; i < 10; i++) {
        data[i] = i; // data[i] sama artinya dengan *(data + i)
    }

    printf("\nAlamat awal data: %p\n", (void *)data);

    // Sekarang minta PERBESAR kamar ini jadi cukup untuk 1000 angka int,
    // pakai realloc -- BUKAN malloc baru + copy manual.
    // realloc akan:
    //  - coba perbesar chunk DI TEMPAT yang sama kalau ada ruang kosong
    //    bersebelahan yang cukup (memanfaatkan consolidation/top chunk)
    //  - kalau tidak cukup, ALOKASI BARU di tempat lain, salin data lama,
    //    lalu free chunk lama secara otomatis
    int *data_besar = realloc(data, 1000 * sizeof(int));
    if (data_besar == NULL) {
        // PENTING: kalau realloc gagal, 'data' ASLI masih valid dan utuh.
        // Jangan langsung anggap 'data' rusak.
        printf("Realloc gagal, data lama (%p) masih aman dipakai\n",
               (void *)data);
        free(data); // tetap harus dibersihkan
        return 1;
    }

    printf("Alamat setelah realloc: %p\n", (void *)data_besar);

    // Cek apakah alamatnya berubah atau tetap
    if (data_besar == data) {
        printf("==> Alamat TETAP SAMA: allocator memperbesar chunk di tempat\n");
    } else {
        printf("==> Alamat BERUBAH: allocator pindah ke lokasi baru,\n");
        printf("    data lama otomatis disalin & chunk lama di-free internal\n");
    }

    // Verifikasi data lama (0..9) tetap utuh setelah realloc
    printf("\nVerifikasi 10 angka pertama tetap utuh: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", data_besar[i]); // harus tercetak 0 1 2 3 4 5 6 7 8 9
    }
    printf("\n");

    // Isi sisa ruang baru (index 10..999) dengan nilai kuadratnya
    for (int i = 10; i < 1000; i++) {
        data_besar[i] = i * i;
    }

    struct mallinfo2 sesudah = mallinfo2();
    printf("\nSesudah realloc besar -- dipakai: %zu byte, bebas: %zu byte\n",
           sesudah.uordblks, sesudah.fordblks);

    // Bersihkan kamar terakhir (gunakan data_besar, BUKAN data --
    // karena 'data' mungkin sudah tidak valid lagi setelah realloc pindah)
    free(data_besar);

    // Coba kembalikan memori bebas ke OS (kalau ada yang bisa dilepas)
    // Parameter 0 berarti "biarkan minimal sedikit ruang cadangan di top chunk"
    malloc_trim(0);

    struct mallinfo2 akhir = mallinfo2();
    printf("Setelah free + malloc_trim -- dipakai: %zu byte, bebas: %zu byte\n",
           akhir.uordblks, akhir.fordblks);

    return 0;
}