// 01_dasar.c
// Konsep: siklus paling dasar malloc -> pakai -> free
#include <stdio.h>   // untuk printf
#include <stdlib.h>  // untuk malloc, free

int main() {
    // Minta 1 kamar (chunk) cukup untuk 1 angka int (biasanya 4 byte)
    // malloc MENGEMBALIKAN ALAMAT kamar tersebut, bukan datanya langsung
    int *umur = malloc(sizeof(int));

    // SELALU cek apakah malloc berhasil.
    // Kalau heap penuh / OS menolak, malloc mengembalikan NULL (alamat kosong)
    if (umur == NULL) {
        printf("Gagal alokasi memori!\n");
        return 1; // keluar dari program, tidak lanjut karena tidak ada kamar
    }

    // Isi "kamar" itu dengan nilai 25
    // *umur artinya "pergi ke alamat yang ditunjuk umur, lalu tulis di sana"
    *umur = 25;

    // Baca isi kamar itu dan tampilkan
    printf("Umur disimpan di alamat %p, isinya: %d\n", (void *)umur, *umur);

    // Kembalikan kamar ke allocator (jadi "kosong", siap dipakai ulang)
    // SETELAH ini, *umur TIDAK BOLEH dipakai lagi (dangling pointer)
    free(umur);

    // Praktik baik: set jadi NULL setelah free,
    // supaya kalau ada yang salah pakai lagi, langsung ketahuan (crash jelas)
    umur = NULL;

    return 0; // program selesai, sukses
}