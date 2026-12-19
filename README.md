\# VALORANT - Map \& Site Navigation



\## Identitas Mahasiswa



\- Nama: Rifat Manaf Shadiq

\- NIM: 103042680105

\- Kelas: BS1IF-49-PJJ-03

\- Mata Kuliah: Struktur Data

\- Semester: Ganjil 2026/2027

\- Jenis Tugas: Individu



\## Deskripsi Program



TubesStdValorant merupakan aplikasi berbasis console

menggunakan bahasa pemrograman C++ yang mereplikasi

mekanik Map \& Site Navigation pada game Valorant.



Program ini menggunakan map Ascent yang disederhanakan

menjadi 11 lokasi yang saling terhubung. Pemain dapat

berpindah lokasi, memilih spawn, mencari rute terpendek,

serta membuka dan menutup jalur tertentu.



\## Struktur Data



\### 1. Graph



Graph digunakan untuk merepresentasikan lokasi dan

hubungan antarjalur pada map Ascent.



\- Vertex: lokasi pada map.

\- Edge: jalur yang menghubungkan dua lokasi.

\- Representasi: Adjacency Matrix.

\- Jenis: Undirected Graph.



\### 2. Circular Queue



Circular Queue digunakan untuk menyimpan antrean

vertex selama proses pencarian rute menggunakan BFS.



Queue menerapkan prinsip First In First Out (FIFO).



Kedua struktur data diimplementasikan secara manual

tanpa menggunakan container STL sebagai pengganti ADT.



\## Algoritma



Program menggunakan Breadth-First Search (BFS)

untuk mencari rute dengan jumlah perpindahan

paling sedikit dari lokasi awal menuju tujuan.



\## Fitur Program



1\. Display Map

2\. Select Spawn

3\. Current Location

4\. Move Player

5\. Find Shortest Route (BFS)

6\. Block Path

7\. Unblock Path

8\. Display Blocked Paths

9\. Search Location

10\. Reset Round



\## Daftar Lokasi



| ID | Lokasi |

|---|---|

| 0 | Attacker Spawn |

| 1 | Defender Spawn |

| 2 | A Lobby |

| 3 | A Main |

| 4 | A Site |

| 5 | Mid |

| 6 | A Tree |

| 7 | Market |

| 8 | B Lobby |

| 9 | B Main |

| 10 | B Site |



\## Struktur File



\- main.cpp : Program dan menu utama.

\- navigation.h : Deklarasi ADT dan subprogram.

\- navigation.cpp : Implementasi Graph, Queue, BFS,

&#x20; dan fitur navigasi.

\- TubesStdValorant.cbp : File project Code::Blocks.

\- README.md : Dokumentasi program.

\- .gitignore : Konfigurasi pengecualian file Git.



\## Cara Menjalankan Program



\### Menggunakan Code::Blocks



1\. Clone atau download repository.

2\. Buka file TubesStdValorant.cbp.

3\. Pastikan GNU GCC Compiler tersedia.

4\. Tekan F9 (Build and Run).

5\. Pilih menu sesuai fitur yang ingin digunakan.



\### Menggunakan Compiler G++



Jalankan perintah berikut:



```bash

g++ main.cpp navigation.cpp -o ValorantNavigation

```



Untuk Windows:



```cmd

ValorantNavigation.exe

```



\## Contoh Pencarian Rute



Lokasi awal: Attacker Spawn



Tujuan: A Site



Rute:



Attacker Spawn -> A Lobby -> A Main -> A Site



Total perpindahan: 3



\## Pengujian



Program telah dijalankan menggunakan Code::Blocks

dan seluruh fitur utama telah diuji oleh saya.



\## Batasan Program



\- Map Ascent merupakan representasi yang disederhanakan.

\- Rute dihitung berdasarkan jumlah perpindahan,

&#x20; bukan jarak fisik atau waktu perjalanan.

\- Program berbasis console.

\- Data hanya disimpan selama program berjalan.



\## Kesimpulan



Implementasi Graph dan Circular Queue dapat digunakan

untuk mereplikasi mekanik navigasi map pada Valorant.

Algoritma BFS memungkinkan pemain menemukan rute

terpendek serta rute alternatif ketika jalur ditutup.



\## Tujuan Pengembangan



Program ini dibuat untuk memenuhi Tugas Besar

Mata Kuliah Struktur Data Semester Ganjil 2026/2027.

