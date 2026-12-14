# AGENTS.md — Aturan kerja OpenCode untuk proyek K12

Aturan ini mengikat semua tahap 01–12. Baca bersama `00_README.md` dan `PROJECT_SPEC.md`.

## 1. Provider & biaya (mutlak)
- Gunakan **hanya Big Pickle melalui OpenCode**. Dilarang memakai/mengonfigurasi/berpindah ke provider atau model lain, termasuk fallback/auto-switch.
- Hanya selama akses **benar-benar gratis** dan tersedia.
- **FULL STOP** jika Big Pickle kena limit/rate limit, tidak tersedia, minta upgrade/pembayaran/API key berbayar, atau status gratis tidak pasti. Saat FULL STOP: jangan retry berulang, jangan pindah model, jangan buat akun/layanan, jangan aktifkan billing/kartu.
- GitHub Codespaces hanya dalam kuota gratis. Jika habis/berisiko biaya: FULL STOP.
- Saat berhenti: simpan pekerjaan lokal, catat tahap terakhir + alasan di `PROGRESS.md`, laporkan; lanjut hanya setelah pengguna meminta eksplisit dan akses gratis tersedia.

## 2. Urutan kerja
- Kerjakan **satu prompt per tahap**, berurutan 01→12. Jangan melompat atau menggabung tahap.
- Sebelum mengubah file, baca file terkait. Jangan menimpa pekerjaan yang sudah ada tanpa memeriksa.
- Setelah tiap tahap: simpan file, perbarui `PROGRESS.md` dengan bukti aktual, laporkan file dibuat/diubah, perintah, hasil, dan masalah tersisa.
- Jangan menulis kode fitur pada tahap 01. Jangan lanjut ke tahap berikutnya sebelum hasil tahap ini dilaporkan.

## 3. Bahasa & teknologi utama
- Implementasi utama **C++17**, compiler `g++`, standard library.
- Dilarang memakai Python sebagai implementasi/generator/validator utama (boleh hanya jika diminta eksplisit untuk alat bantu, tetap bukan pengganti C++).
- Aplikasi console/menu teks, kecil, modular, dapat dikompilasi/dijalankan/diuji.

## 4. Data sintetis
- **Tepat 30 record** fiktif; bukan data nyata.
- Default seed `42`; seed sama + algoritma sama → dataset reproducible.
- ID unik; relasi antarvariabel wajar; tidak ada pembagian nol/nilai negatif tak sah.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE` (bukan 0). Nilai di luar rentang = `INVALID`. Hanya `VALID` dihitung & diranking.

## 5. Larangan fungsi pengganti materi RPS
- Sorting manual (mis. Selection Sort) — **dilarang `std::sort`**.
- Searching manual (mis. Linear Search) — **dilarang `std::find`**.
- Linked List manual — **dilarang `std::list`**.
- Stack LIFO manual — **dilarang `std::stack`**.
- Pointer & Call Stack harus nyata (bukan sekadar komentar), dengan demonstrasi pada source dan output.

## 6. Perhitungan
- Simpan presisi internal; tampilkan skor 2 desimal; jangan bulatkan sebelum agregasi.
- Salin bobot apa adanya (`PROJECT_SPEC.md §10`): M1 = 50/30/20, M2 = 45/35/20, final 0.50/0.50. Jangan mengubah bobot.
- Normalisasi min–maks hanya dari record `VALID` pada dataset & skenario yang sama. `max == min` → skor 50 untuk indikator itu, jelaskan.
- Formula/bobot/rubrik = simulasi UAS, bukan kebijakan resmi/standar keselamatan/sertifikasi.

## 7. Kejujuran hasil
- Jangan mengklaim build/test berhasil bila belum dijalankan. Catat `PASS`/`FAIL`/`NOT RUN` berdasarkan bukti; simpan log ringkas di file.
- Jangan mengarang URL, angka, atau status deploy.

## 8. Keamanan & publikasi
- Jangan menaruh token/password/API key/secret di source, konfigurasi, commit, README, atau repo.
- Jangan `git push` atau mengaktifkan GitHub Pages tanpa **persetujuan eksplisit** mahasiswa/kelompok bahwa repo boleh publik dan hasil boleh dipublikasikan.
- Periksa tidak ada data pribadi/identitas nyata/kredensial sebelum publikasi.
- Jangan mengubah visibility/permission/billing/pengaturan organisasi tanpa kewenangan.
- Jika publikasi terhalang: catat `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`/`NOT VERIFIED` dan jelaskan; jangan pakai tautan palsu.

## 9. Efisiensi & kontrol perubahan
- Baca hanya file relevan; jangan cetak seluruh dataset/source di percakapan.
- Ubah hanya file yang diperlukan tahap ini; jangan membuat ulang semua file tanpa alasan.
- Jangan commit kecuali diminta eksplisit.

## 10. Konvensi proyek (target)
- Struktur: `src/` (aplikasi), `tools/` (generator), `data/` (CSV), `docs/` (desain & laporan), `tests/`/`evidence/` (bukti), `web/` + `docs/` (demo, tahap 12).
- File dokumentasi berbahasa Indonesia; nama fungsi/field konsisten dengan `PROJECT_SPEC.md`.
