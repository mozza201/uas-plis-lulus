# Audit Final — K12

> Audit dilakukan pada sesi tahap 12 di Codespace. Hasil di bawah adalah hasil aktual yang tersimpan di `evidence/`, bukan asumsi.

## 1. Ringkasan status

| Area | Status | Keterangan |
|---|---|---|
| Build aplikasi C++17 | PASS | Exit 0, tanpa warning; `evidence/stage12_build.log` 0 byte |
| Harness 106 pemeriksaan | PASS | 106 PASS, 0 FAIL; `evidence/stage12_test.log` |
| ASan/UBSan | PASS | 106 PASS, tidak ada laporan memori; `evidence/stage12_sanitizer.log` |
| Validator dataset | PASS | 30 record, header/status/metadata valid; `evidence/stage12_validate.log` |
| Validator negatif | PASS | 4 fixture/dataset ditolak; log tahap 11 |
| Web syntax | PASS | `node --check` exit 0; `evidence/stage12_web_syntax.log` 0 byte |
| Web parity | PASS | 13/13; `evidence/stage12_web_parity.log` |
| Web static | PASS | 7/7; `evidence/stage12_web_static.log` |
| UI browser | NOT RUN | Tidak ada browser terpasang |
| Mermaid render | NOT RUN | `mmdc` tidak tersedia |
| Secret audit | PASS | Tidak ditemukan pola kredensial; `evidence/stage12_secret_audit.log` |
| Free-tier audit | PASS | Tidak ada dependency/hosting berbayar; `evidence/stage12_free_tier_audit.log` |
| Forbidden C++ audit | PASS | Tidak ada `std::sort`, `std::find`, `std::list`, `std::stack` |
| Publikasi | DEPLOY_BLOCKED | Persetujuan eksplisit belum diberikan; tidak ada push/Pages |

## 2. Audit rahasia

Perintah utama ada di `evidence/stage12_secret_audit.log`. Lingkup: seluruh file proyek, mengecualikan `.git`.

Yang diperiksa:

- pola token GitHub (`ghp_`, `gho_`, `ghu_`, `ghs_`, `ghr_`, `github_pat_`);
- pola API key umum (`sk-`, `AKIA...`, variabel environment populer);
- header private key;
- assignment `password`, `passwd`, `secret`, `api_key`, `access_token`, `auth_token`;
- file `.env`, `.env.*`, `*.pem`, `*.key`, `id_rsa`, `id_ed25519`, `credentials`, `credentials.json`;
- indikasi email pada `data/`, `docs/`, `README.md`.

Hasil:

- Tidak ada pola kredensial yang cocok.
- Tidak ada file kredensial/private key umum.
- Tidak ada email/identitas pribadi pada dataset/dokumen yang diperiksa.
- Log hanya mencetak nama pola dan status bersih; tidak mencetak nilai rahasia.

Catatan: audit pola tidak membuktikan keamanan absolut. Repository remote terdeteksi publik, tetapi publikasi demo tetap memerlukan persetujuan eksplisit.

## 3. Audit full-online/free-tier

Perintah dan hasil ada di `evidence/stage12_free_tier_audit.log`.

- Tidak ada `package.json`, lockfile npm/yarn/pnpm, `requirements.txt`, `Pipfile`, `poetry.lock`, `Cargo.toml`, `go.mod`, `composer.json`, `Gemfile`, atau `node_modules`.
- Demo web hanya HTML/CSS/JavaScript lokal; tidak ada CDN, API eksternal, database, atau font eksternal.
- Tidak ada `npm install`, `pip install`, atau pemasangan dependency baru pada tahap 12.
- Tidak ada aktivasi billing, kartu, langganan, atau hosting pihak ketiga.
- Kata `billing` ditemukan di README hanya sebagai kalimat larangan, bukan konfigurasi layanan.
- Kuota gratis Big Pickle/Codespaces dapat berubah; jika habis, pekerjaan harus FULL STOP tanpa berpindah provider atau mengaktifkan pembayaran.

## 4. Audit fungsi terlarang C++

Perintah dan hasil ada di `evidence/stage12_forbidden_audit.log`.

Lingkup: `src/`, `tools/`, `tests/*.cpp`.

| Fungsi pengganti | Hasil |
|---|---|
| `std::sort` | Tidak ditemukan |
| `std::find` | Tidak ditemukan |
| `std::list` | Tidak ditemukan |
| `std::stack` | Tidak ditemukan |
| `#include <list>` | Tidak ditemukan |
| `#include <stack>` | Tidak ditemukan |

Implementasi manual yang terkonfirmasi:

- `selectionSort`, `selectionSortByScore`, `selectionSortByPriority`.
- `linearSearchById`, `linearSearchByLab`.
- `Node* next`, `Node* head_`, operasi linked list manual.
- `ActionStack` dengan array `items_[kKapasitas]` dan indeks `top_`.

Istilah `.find`/`.sort` pada JavaScript test bukan pengganti materi C++17.

## 5. Audit publikasi dan URL

Status aktual:

| Item | Nilai |
|---|---|
| Remote | `https://github.com/mozza201/uas-plis-lulus` |
| Visibilitas remote saat diperiksa | PUBLIC |
| Autentikasi GitHub CLI | Terautentikasi; token tidak dicatat |
| Persetujuan publikasi eksplisit | Belum diberikan |
| Commit | Belum dilakukan pada tahap 12 |
| Push | Belum dilakukan |
| GitHub Pages | Belum diaktifkan |
| URL demo | NOT VERIFIED |
| Status file | `WEB_DEMO_URL.txt` berisi `DEPLOY_BLOCKED` |

Tidak ada URL palsu yang dibuat. Repository publik bukan bukti bahwa demo sudah terbit atau lolos uji tanpa login.

## 6. Keterbatasan audit

1. UI browser belum dijalankan; hanya mesin JavaScript, sintaks, dan struktur statis yang diuji.
2. Mermaid belum dirender; flowchart diperiksa sebagai dokumen sumber.
3. Audit rahasia berbasis pola, bukan pemindaian keamanan menyeluruh.
4. Deployment belum diuji karena belum ada persetujuan; status URL harus tetap `NOT VERIFIED`.
5. Tidak ada klaim bahwa dataset sintetis mewakili populasi nyata atau memenuhi standar keselamatan.
