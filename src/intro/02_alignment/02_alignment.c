// 02_alignment.c
// Konsep: melihat LANGSUNG bukti alignment 16 byte & internal fragmentation
// Kita minta beberapa ukuran kecil yang BEDA, lalu lihat jarak alamatnya
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Minta 4 "kamar" dengan ukuran user berbeda-beda secara sengaja:
    // 1, 10, 15, 24 byte -- semua ini menurut teori jatuh di chunk 32 byte
    void *p1 = malloc(1);   // diminta 1 byte (9 karena 1 + 8 header = 9, dibulatkan ke 16)
    void *p2 = malloc(10);  // diminta 10 byte (18 karena 10 + 8 header = 18, dibulatkan ke 32)
    void *p3 = malloc(15);  // diminta 15 byte (23 karena 15 + 8 header = 23, dibulatkan ke 32)
    void *p4 = malloc(24);  // diminta 24 byte (32 karena 24 + 8 header = 32, dibulatkan ke 32)

    // Cek semua berhasil (idealnya tiap malloc dicek sendiri,
    // disingkat di sini demi keringkasan tutorial)
    if (!p1 || !p2 || !p3 || !p4) {
        printf("Alokasi gagal\n");
        return 1;
    }

    // Tampilkan alamat tiap pointer dalam HEXADESIMAL
    printf("p1 (minta 1 byte) : %p\n", p1);
    printf("p2 (minta 10 byte): %p\n", p2);
    printf("p3 (minta 15 byte): %p\n", p3);
    printf("p4 (minta 24 byte): %p\n", p4);

    // Hitung JARAK antar alamat berurutan.
    // (long) untuk ubah pointer jadi angka biasa supaya bisa dikurangkan
    // Jarak ini = ukuran CHUNK SEBENARNYA (bukan ukuran yang diminta!)
    printf("\nJarak p2 - p1 = %ld byte  (ukuran chunk p1 sebenarnya)\n",
           (long)p2 - (long)p1);
    printf("Jarak p3 - p2 = %ld byte  (ukuran chunk p2 sebenarnya)\n",
           (long)p3 - (long)p2);
    printf("Jarak p4 - p3 = %ld byte  (ukuran chunk p3 sebenarnya)\n",
           (long)p4 - (long)p3);

    // Yang akan kamu lihat: walau diminta 1, 10, atau 15 byte,
    // jaraknya KEMUNGKINAN BESAR sama (misal 32 byte) -- karena glibc
    // membulatkan semua ke chunk minimum yang sama (MINSIZE 32 byte)
    // NOTE: angka pasti bisa beda tergantung versi glibc / opsi kompilasi,
    // tapi pola "dibulatkan ke kelipatan 16" akan selalu terlihat.

    // Jadi hasil 32 artinya:
    // p1 mulai di alamat 0x1000
    // p2 mulai 32 byte setelah p1
    // berarti area chunk milik p1 memakan jarak 32 byte sampai chunk berikutnya

    // Bersihkan semua kamar yang dipakai
    free(p1);
    free(p2);
    free(p3);
    free(p4);

    return 0;
}