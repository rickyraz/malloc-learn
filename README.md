# Malloc Tutorial

Kumpulan contoh kecil untuk belajar `malloc`, `free`, alignment, fragmentasi,
consolidation, tcache, `realloc`, dan statistik heap.

## Cara memakai

Compile semua program:

```sh
make
```

Lihat daftar program dan perintah run:

```sh
make list
```

Jalankan contoh tertentu:

```sh
make run-01
make run-02
make run-03
make run-04
make run-04b
make run-05
```

Program intro hasil compile akan berada di folder `build/intro/`, meniru
struktur `src/intro/`.

Jalankan langsung binary hasil compile:

```sh
./build/intro/01_dasar/01_dasar
./build/intro/02_alignment/02_alignment
./build/intro/03_fragmentasi/03_fragmentasi
./build/intro/04_prev_size_consolidation/04_prev_size_consolidation
./build/intro/04b_tcache_vs_topchunk/04b_tcache_vs_topchunk
./build/intro/05_mallinfo_realloc/05_mallinfo_realloc

Folder proyek baru yang akan kita isi:

- `src/01_pointer_alokasi_tunggal`
- `src/02_dynamic_array`
- `src/03_string_builder`
- `src/04_mini_allocator`
- `src/05_free_list_allocator`
- `src/06_split_coalesce`
```

Bersihkan hasil compile:

```sh
make clean
```

## Catatan

Contoh `05_mallinfo_realloc.c` memakai `mallinfo2()` dan `malloc_trim()`, yang
tersedia di glibc/Linux. Kalau dikompilasi di sistem non-Linux, contoh tersebut
mungkin perlu penyesuaian.
