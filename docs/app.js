(function (global) {
  'use strict';

  const HEADER = [
    'id', 'nama_lab', 'pemohon', 'slot_tersedia', 'kesesuaian_waktu',
    'durasi_jam', 'kesesuaian_fasilitas', 'kapasitas_orang',
    'prioritas_level', 'data_origin', 'seed', 'status'
  ];

  const LAB_DIKENAL = [
    'Lab Komputasi A', 'Lab Komputasi B', 'Lab Jaringan', 'Lab Multimedia',
    'Lab Elektronika', 'Lab Robotika', 'Lab Kimia Dasar', 'Lab Fisika Terapan'
  ];

  const DATASET_CSV = `id,nama_lab,pemohon,slot_tersedia,kesesuaian_waktu,durasi_jam,kesesuaian_fasilitas,kapasitas_orang,prioritas_level,data_origin,seed,status
LAB-001,Lab Komputasi A,Ujian Praktikum Basis Data,12,100.0,1.0,98.0,60,4,SYNTHETIC,42,VALID
LAB-002,Lab Robotika,Tim Proyek Capstone,0,12.0,8.0,20.0,8,1,SYNTHETIC,42,VALID
LAB-003,Lab Multimedia,Workshop IoT,6,65.0,3.0,100.0,28,2,SYNTHETIC,42,VALID
LAB-004,Lab Kimia Dasar,Kelas IF-2A,4,48.0,0.5,0.0,24,0,SYNTHETIC,42,VALID
LAB-005,Lab Jaringan,Unit Riset Embedded,5,0.0,6.5,55.0,24,3,SYNTHETIC,42,VALID
LAB-006,Lab Fisika Terapan,Kelas SI-1B,3,70.0,2.0,72.0,20,1,SYNTHETIC,42,VALID
LAB-007,Lab Jaringan,Pelatihan Git Dasar,5,69.8,3.8,60.3,25,1,SYNTHETIC,42,VALID
LAB-008,Lab Komputasi B,Unit Riset Embedded,8,67.6,4.3,73.7,38,1,SYNTHETIC,42,VALID
LAB-009,Lab Multimedia,Kelas IF-2A,6,72.9,1.6,79.9,28,3,SYNTHETIC,42,VALID
LAB-010,Lab Robotika,Ujian Praktikum Basis Data,2,52.6,1.8,94.3,15,4,SYNTHETIC,42,VALID
LAB-011,Lab Elektronika,Tim Lomba Robotik,4,72.1,2.7,42.2,15,2,SYNTHETIC,42,VALID
LAB-012,Lab Jaringan,Workshop IoT,6,70.3,3.6,79.7,27,2,SYNTHETIC,42,VALID
LAB-013,Lab Kimia Dasar,Unit Riset Embedded,4,74.3,4.8,84.3,28,3,SYNTHETIC,42,VALID
LAB-014,Lab Komputasi A,Unit Riset Embedded,10,88.2,4.8,46.0,60,4,SYNTHETIC,42,VALID
LAB-015,Lab Jaringan,Tim Lomba Robotik,3,59.6,4.6,35.7,22,2,SYNTHETIC,42,VALID
LAB-016,Lab Fisika Terapan,Pelatihan Git Dasar,3,60.6,3.1,94.7,24,2,SYNTHETIC,42,VALID
LAB-017,Lab Komputasi B,Pelatihan Git Dasar,7,72.8,2.8,49.8,35,0,SYNTHETIC,42,VALID
LAB-018,Lab Elektronika,Kelompok Tugas Akhir,1,71.0,3.2,75.8,15,2,SYNTHETIC,42,VALID
LAB-019,Lab Komputasi A,Kelas SI-1B,9,83.8,2.0,47.5,57,1,SYNTHETIC,42,VALID
LAB-020,Lab Komputasi B,Ujian Praktikum Jaringan,9,83.4,1.6,95.1,33,4,SYNTHETIC,42,VALID
LAB-021,Lab Komputasi A,Kelompok Studi Sistem Cerdas,10,96.8,4.5,36.4,58,3,SYNTHETIC,42,VALID
LAB-022,Lab Fisika Terapan,Kelompok Studi Sistem Cerdas,4,69.4,5.9,79.8,23,3,SYNTHETIC,42,VALID
LAB-023,Lab Komputasi A,Kelompok Studi Sistem Cerdas,11,90.3,4.8,60.4,60,2,SYNTHETIC,42,VALID
LAB-024,Lab Robotika,Unit Riset Embedded,3,69.0,4.5,83.1,17,3,SYNTHETIC,42,VALID
LAB-025,Lab Robotika,Kelas SI-1B,4,61.3,2.8,87.7,17,2,SYNTHETIC,42,VALID
LAB-026,Lab Jaringan,Ujian Praktikum Jaringan,5,74.6,2.2,100.0,25,4,SYNTHETIC,42,VALID
LAB-027,Lab Multimedia,Kelompok Studi Sistem Cerdas,7,79.8,6.1,33.2,27,2,SYNTHETIC,42,VALID
LAB-028,Lab Fisika Terapan,Kelompok Tugas Akhir,4,58.3,3.7,81.1,23,2,SYNTHETIC,42,VALID
LAB-029,Lab Fisika Terapan,Kelompok Tugas Akhir,4,58.3,3.7,81.1,23,2,SYNTHETIC,42,VALID
LAB-030,Lab Fisika Terapan,Kelompok Studi Sistem Cerdas,2,68.2,5.5,88.5,23,3,SYNTHETIC,42,VALID`;

  const TOKEN_KOSONG = new Set(['', '-', 'na', 'n/a', 'null']);

  function trim(text) {
    return String(text == null ? '' : text).trim();
  }

  function pecahCsv(baris) {
    const hasil = [];
    let field = '';
    let dalamKutip = false;
    for (const ch of String(baris)) {
      if (ch === '"') {
        dalamKutip = !dalamKutip;
      } else if (ch === ',' && !dalamKutip) {
        hasil.push(trim(field));
        field = '';
      } else {
        field += ch;
      }
    }
    hasil.push(trim(field));
    return hasil;
  }

  function parseToken(token) {
    const teks = trim(token);
    if (TOKEN_KOSONG.has(teks.toLowerCase())) {
      return null;
    }
    const angka = Number(teks);
    return Number.isFinite(angka) ? angka : NaN;
  }

  function statusAlasan(kurang, tidakSah) {
    if (tidakSah.length > 0) {
      let alasan = 'INVALID: ' + tidakSah.join(', ');
      if (kurang.length > 0) {
        alasan += '; DATA_INCOMPLETE: ' + kurang.join(', ');
      }
      return alasan;
    }
    if (kurang.length > 0) {
      return 'DATA_INCOMPLETE: ' + kurang.join(', ');
    }
    return '';
  }

  function klasifikasi(candidate) {
    const kurang = [];
    const tidakSah = [];

    function cekTeks(nilai, nama) {
      if (trim(nilai) === '') {
        kurang.push(nama + ' kosong');
      }
    }

    function cekInt(nilai, bawah, atas, nama) {
      if (nilai === null || nilai === undefined) {
        kurang.push(nama + ' tidak diketahui');
      } else if (!Number.isInteger(nilai)) {
        tidakSah.push(nama + ' bukan bilangan bulat');
      } else if (nilai < bawah || nilai > atas) {
        tidakSah.push(nama + ' di luar rentang');
      }
    }

    function cekDouble(nilai, bawah, atas, nama) {
      if (nilai === null || nilai === undefined) {
        kurang.push(nama + ' tidak diketahui');
      } else if (!Number.isFinite(nilai)) {
        tidakSah.push(nama + ' bukan angka');
      } else if (nilai < bawah || nilai > atas) {
        tidakSah.push(nama + ' di luar rentang');
      }
    }

    cekTeks(candidate.id, 'id');
    cekTeks(candidate.nama_lab, 'nama_lab');
    cekTeks(candidate.pemohon, 'pemohon');
    cekInt(candidate.slot_tersedia, 0, 12, 'slot_tersedia');
    cekDouble(candidate.kesesuaian_waktu, 0, 100, 'kesesuaian_waktu');
    cekDouble(candidate.kesesuaian_fasilitas, 0, 100, 'kesesuaian_fasilitas');
    cekInt(candidate.kapasitas_orang, 0, 60, 'kapasitas_orang');
    cekInt(candidate.prioritas_level, 0, 4, 'prioritas_level');

    if (candidate.durasi_jam === null || candidate.durasi_jam === undefined) {
      kurang.push('durasi_jam tidak diketahui');
    } else if (!Number.isFinite(candidate.durasi_jam)) {
      tidakSah.push('durasi_jam bukan angka');
    } else if (candidate.durasi_jam <= 0 || candidate.durasi_jam > 8) {
      tidakSah.push('durasi_jam di luar rentang');
    }

    if (trim(candidate.nama_lab) !== '' && !LAB_DIKENAL.includes(trim(candidate.nama_lab))) {
      tidakSah.push('nama_lab di luar 8 profil');
    }
    if (trim(candidate.data_origin) !== 'SYNTHETIC') {
      tidakSah.push('data_origin bukan SYNTHETIC');
    }
    if (candidate.seed !== 42) {
      tidakSah.push('seed bukan 42');
    }

    candidate.id = trim(candidate.id);
    candidate.nama_lab = trim(candidate.nama_lab);
    candidate.pemohon = trim(candidate.pemohon);
    candidate.data_origin = trim(candidate.data_origin);

    if (tidakSah.length > 0) {
      candidate.status = 'INVALID';
    } else if (kurang.length > 0) {
      candidate.status = 'DATA_INCOMPLETE';
    } else {
      candidate.status = 'VALID';
    }
    candidate.alasan = statusAlasan(kurang, tidakSah);
    return candidate;
  }

  function buatCandidate(nilai, sumber) {
    const candidate = {
      id: trim(nilai.id),
      nama_lab: trim(nilai.nama_lab),
      pemohon: trim(nilai.pemohon),
      slot_tersedia: nilai.slot_tersedia,
      kesesuaian_waktu: nilai.kesesuaian_waktu,
      durasi_jam: nilai.durasi_jam,
      kesesuaian_fasilitas: nilai.kesesuaian_fasilitas,
      kapasitas_orang: nilai.kapasitas_orang,
      prioritas_level: nilai.prioritas_level,
      data_origin: trim(nilai.data_origin),
      seed: nilai.seed,
      status: '',
      alasan: '',
      sumber: sumber || 'dataset',
      s_slot: null,
      s_waktu: null,
      s_durasi: null,
      s_fasilitas: null,
      s_kapasitas: null,
      s_prioritas: null,
      m1: null,
      m2: null,
      skor_akhir: null
    };
    return klasifikasi(candidate);
  }

  function parseDataset(csv) {
    const lines = String(csv)
      .replace(/\r/g, '')
      .split('\n')
      .filter((line) => trim(line) !== '');
    if (lines.length === 0) {
      throw new Error('CSV kosong');
    }
    const header = pecahCsv(lines[0]);
    if (header.length !== HEADER.length) {
      throw new Error('header harus 12 kolom');
    }
    header.forEach((nama, i) => {
      if (nama !== HEADER[i]) {
        throw new Error('header kolom ' + (i + 1) + ' tidak sesuai');
      }
    });
    return lines.slice(1).map((line, i) => {
      const field = pecahCsv(line);
      if (field.length !== HEADER.length) {
        throw new Error('baris ' + (i + 2) + ' tidak memiliki 12 kolom');
      }
      return buatCandidate({
        id: field[0],
        nama_lab: field[1],
        pemohon: field[2],
        slot_tersedia: parseToken(field[3]),
        kesesuaian_waktu: parseToken(field[4]),
        durasi_jam: parseToken(field[5]),
        kesesuaian_fasilitas: parseToken(field[6]),
        kapasitas_orang: parseToken(field[7]),
        prioritas_level: parseToken(field[8]),
        data_origin: field[9],
        seed: parseToken(field[10])
      }, 'dataset');
    });
  }

  function datasetAwal() {
    return parseDataset(DATASET_CSV);
  }

  function candidateDariForm(nilai) {
    return buatCandidate({
      id: nilai.id,
      nama_lab: nilai.nama_lab,
      pemohon: nilai.pemohon,
      slot_tersedia: parseToken(nilai.slot_tersedia),
      kesesuaian_waktu: parseToken(nilai.kesesuaian_waktu),
      durasi_jam: parseToken(nilai.durasi_jam),
      kesesuaian_fasilitas: parseToken(nilai.kesesuaian_fasilitas),
      kapasitas_orang: parseToken(nilai.kapasitas_orang),
      prioritas_level: parseToken(nilai.prioritas_level),
      data_origin: 'SYNTHETIC',
      seed: 42
    }, 'input');
  }

  function normalisasiBenefit(nilai, min, max) {
    if (max === min) {
      return 50;
    }
    return 100 * (nilai - min) / (max - min);
  }

  function normalisasiCost(nilai, min, max) {
    if (max === min) {
      return 50;
    }
    return 100 * (max - nilai) / (max - min);
  }

  function batasNilai(data, ambil) {
    let min = null;
    let max = null;
    data.forEach((c) => {
      const v = ambil(c);
      if (min === null || v < min) {
        min = v;
      }
      if (max === null || v > max) {
        max = v;
      }
    });
    return { min, max };
  }

  function bersihkanSkor(c) {
    c.s_slot = null;
    c.s_waktu = null;
    c.s_durasi = null;
    c.s_fasilitas = null;
    c.s_kapasitas = null;
    c.s_prioritas = null;
    c.m1 = null;
    c.m2 = null;
    c.skor_akhir = null;
    return c;
  }

  function scoreDataset(data) {
    const hasil = data.map((c) => bersihkanSkor({ ...c }));
    const valid = hasil.filter((c) => c.status === 'VALID');
    if (valid.length === 0) {
      return hasil;
    }

    const slot = batasNilai(valid, (c) => c.slot_tersedia);
    const waktu = batasNilai(valid, (c) => c.kesesuaian_waktu);
    const durasi = batasNilai(valid, (c) => c.durasi_jam);
    const fasilitas = batasNilai(valid, (c) => c.kesesuaian_fasilitas);
    const kapasitas = batasNilai(valid, (c) => c.kapasitas_orang);
    const prioritas = batasNilai(valid, (c) => c.prioritas_level * 25);

    valid.forEach((c) => {
      c.s_slot = normalisasiBenefit(c.slot_tersedia, slot.min, slot.max);
      c.s_waktu = normalisasiBenefit(c.kesesuaian_waktu, waktu.min, waktu.max);
      c.s_durasi = normalisasiCost(c.durasi_jam, durasi.min, durasi.max);
      c.s_fasilitas = normalisasiBenefit(c.kesesuaian_fasilitas, fasilitas.min, fasilitas.max);
      c.s_kapasitas = normalisasiBenefit(c.kapasitas_orang, kapasitas.min, kapasitas.max);
      c.s_prioritas = normalisasiBenefit(c.prioritas_level * 25, prioritas.min, prioritas.max);
      c.m1 = 0.50 * c.s_slot + 0.30 * c.s_waktu + 0.20 * c.s_durasi;
      c.m2 = 0.45 * c.s_fasilitas + 0.35 * c.s_kapasitas + 0.20 * c.s_prioritas;
      c.skor_akhir = 0.50 * c.m1 + 0.50 * c.m2;
    });

    return hasil;
  }

  function lebihDuluSkor(a, b) {
    if (a.skor_akhir !== b.skor_akhir) {
      return a.skor_akhir > b.skor_akhir;
    }
    return a.id < b.id;
  }

  function selectionSort(data) {
    for (let i = 0; i + 1 < data.length; i += 1) {
      let terbaik = i;
      for (let j = i + 1; j < data.length; j += 1) {
        if (lebihDuluSkor(data[j], data[terbaik])) {
          terbaik = j;
        }
      }
      if (terbaik !== i) {
        const sementara = data[i];
        data[i] = data[terbaik];
        data[terbaik] = sementara;
      }
    }
    return data;
  }

  function buildRanking(scored) {
    const ranking = scored
      .filter((c) => c.status === 'VALID')
      .map((c) => ({ ...c }));
    selectionSort(ranking);
    ranking.forEach((c, i) => {
      c.peringkat = i + 1;
    });
    return ranking;
  }

  function cariById(data, id) {
    const target = trim(id);
    for (const c of data) {
      if (c.id === target) {
        return c;
      }
    }
    return null;
  }

  function cariByLab(data, nama) {
    const target = trim(nama).toLowerCase();
    for (const c of data) {
      if (c.nama_lab.toLowerCase() === target) {
        return c;
      }
    }
    return null;
  }

  function ringkasan(data) {
    const hasil = {
      total: data.length,
      valid: 0,
      incomplete: 0,
      invalid: 0,
      rataSkor: null,
      totalSkor: 0
    };
    data.forEach((c) => {
      if (c.status === 'VALID') {
        hasil.valid += 1;
        if (Number.isFinite(c.skor_akhir)) {
          hasil.totalSkor += c.skor_akhir;
        }
      } else if (c.status === 'DATA_INCOMPLETE') {
        hasil.incomplete += 1;
      } else {
        hasil.invalid += 1;
      }
    });
    if (hasil.valid > 0) {
      hasil.rataSkor = hasil.totalSkor / hasil.valid;
    }
    return hasil;
  }

  function formatSkor(nilai) {
    if (nilai === null || nilai === undefined || !Number.isFinite(nilai)) {
      return '—';
    }
    return Number(nilai).toFixed(2);
  }

  function formatAngka(nilai, presisi) {
    if (nilai === null || nilai === undefined || !Number.isFinite(nilai)) {
      return '—';
    }
    return Number(nilai).toFixed(presisi);
  }

  function formatMentah(nilai) {
    if (nilai === null || nilai === undefined || !Number.isFinite(nilai)) {
      return '—';
    }
    return Number.isInteger(nilai) ? String(nilai) : Number(nilai).toFixed(1);
  }

  function setTeks(elemen, teks) {
    elemen.textContent = teks;
  }

  function buatSel(teks, kelas) {
    const td = document.createElement('td');
    td.textContent = teks;
    if (kelas) {
      td.className = kelas;
    }
    return td;
  }

  function badgeStatus(status) {
    const span = document.createElement('span');
    span.className = 'badge badge-' + status.toLowerCase().replace(/_/g, '-');
    span.textContent = status;
    return span;
  }

  function kartuRingkasan(label, nilai) {
    const div = document.createElement('div');
    div.className = 'summary-card';
    const labelEl = document.createElement('span');
    labelEl.className = 'summary-label';
    labelEl.textContent = label;
    const valueEl = document.createElement('strong');
    valueEl.className = 'summary-value';
    valueEl.textContent = nilai;
    div.append(labelEl, valueEl);
    return div;
  }

  function init() {
    const state = {
      data: datasetAwal(),
      scored: [],
      ranking: []
    };

    const els = {
      summary: document.getElementById('summaryCards'),
      message: document.getElementById('statusMessage'),
      dataBody: document.getElementById('dataBody'),
      rankingBody: document.getElementById('rankingBody'),
      addForm: document.getElementById('addForm'),
      searchForm: document.getElementById('searchForm'),
      searchMode: document.getElementById('searchMode'),
      searchInput: document.getElementById('searchInput'),
      searchResult: document.getElementById('searchResult'),
      resetButton: document.getElementById('resetButton'),
      resetForm: document.getElementById('resetForm')
    };

    function pesan(teks, jenis) {
      els.message.textContent = teks;
      els.message.className = 'status-message ' + (jenis || 'info');
    }

    function segarkan(pesanBaru, jenis) {
      state.scored = scoreDataset(state.data);
      state.ranking = buildRanking(state.scored);
      renderRingkasan();
      renderData();
      renderRanking();
      if (pesanBaru) {
        pesan(pesanBaru, jenis);
      }
    }

    function renderRingkasan() {
      const s = ringkasan(state.scored);
      els.summary.replaceChildren(
        kartuRingkasan('Total record', String(s.total)),
        kartuRingkasan('Valid', String(s.valid)),
        kartuRingkasan('Data incomplete', String(s.incomplete)),
        kartuRingkasan('Invalid', String(s.invalid)),
        kartuRingkasan('Rata-rata S', formatSkor(s.rataSkor))
      );
    }

    function renderData() {
      els.dataBody.replaceChildren();
      state.scored.forEach((c) => {
        const tr = document.createElement('tr');
        tr.append(
          buatSel(c.id),
          buatSel(c.nama_lab),
          buatSel(c.pemohon),
          buatSel(formatMentah(c.slot_tersedia), 'num'),
          buatSel(formatMentah(c.kesesuaian_waktu), 'num'),
          buatSel(formatMentah(c.durasi_jam), 'num'),
          buatSel(formatMentah(c.kesesuaian_fasilitas), 'num'),
          buatSel(formatMentah(c.kapasitas_orang), 'num'),
          buatSel(formatMentah(c.prioritas_level), 'num'),
          buatSel(formatSkor(c.m1), 'num'),
          buatSel(formatSkor(c.m2), 'num'),
          buatSel(formatSkor(c.skor_akhir), 'num score-cell')
        );

        const statusTd = document.createElement('td');
        statusTd.className = 'status-cell';
        statusTd.append(badgeStatus(c.status));
        if (c.alasan) {
          const alasan = document.createElement('span');
          alasan.className = 'reason';
          alasan.textContent = c.alasan;
          statusTd.append(alasan);
        }
        tr.append(statusTd);

        const aksiTd = document.createElement('td');
        const tombol = document.createElement('button');
        tombol.type = 'button';
        tombol.className = 'button button-small button-danger';
        tombol.textContent = 'Hapus';
        tombol.dataset.id = c.id;
        tombol.setAttribute('aria-label', 'Hapus record ' + c.id);
        aksiTd.append(tombol);
        tr.append(aksiTd);
        els.dataBody.append(tr);
      });
    }

    function renderRanking() {
      els.rankingBody.replaceChildren();
      if (state.ranking.length === 0) {
        const tr = document.createElement('tr');
        const td = document.createElement('td');
        td.colSpan = 7;
        td.className = 'empty';
        td.textContent = 'Tidak ada record VALID; ranking kosong.';
        tr.append(td);
        els.rankingBody.append(tr);
        return;
      }
      state.ranking.forEach((c) => {
        const tr = document.createElement('tr');
        tr.append(
          buatSel(String(c.peringkat), 'num'),
          buatSel(c.id),
          buatSel(c.nama_lab),
          buatSel(formatSkor(c.m1), 'num'),
          buatSel(formatSkor(c.m2), 'num'),
          buatSel(formatSkor(c.skor_akhir), 'num score-cell'),
          buatSel(c.status)
        );
        els.rankingBody.append(tr);
      });
    }

    function renderHasilCari(c, mode, query) {
      els.searchResult.replaceChildren();
      if (!c) {
        const p = document.createElement('p');
        p.className = 'empty';
        p.textContent = 'Data tidak ditemukan untuk ' + (mode === 'id' ? 'ID' : 'nama lab') + ' "' + query + '".';
        els.searchResult.append(p);
        return;
      }
      const table = document.createElement('table');
      table.className = 'mini-table';
      const thead = document.createElement('thead');
      const headRow = document.createElement('tr');
      ['ID', 'Nama lab', 'Pemohon', 'Status', 'M1', 'M2', 'S'].forEach((teks) => {
        const th = document.createElement('th');
        th.textContent = teks;
        headRow.append(th);
      });
      thead.append(headRow);
      const tbody = document.createElement('tbody');
      const tr = document.createElement('tr');
      tr.append(
        buatSel(c.id),
        buatSel(c.nama_lab),
        buatSel(c.pemohon),
        buatSel(c.status),
        buatSel(formatSkor(c.m1), 'num'),
        buatSel(formatSkor(c.m2), 'num'),
        buatSel(formatSkor(c.skor_akhir), 'num')
      );
      tbody.append(tr);
      table.append(thead, tbody);
      els.searchResult.append(table);
    }

    els.addForm.addEventListener('submit', (event) => {
      event.preventDefault();
      const nilai = Object.fromEntries(new FormData(els.addForm).entries());
      if (trim(nilai.id) === '') {
        pesan('ID wajib diisi. Operasi tambah dibatalkan.', 'error');
        return;
      }
      if (state.data.some((c) => c.id === trim(nilai.id))) {
        pesan('ID "' + trim(nilai.id) + '" sudah ada. Gunakan ID unik.', 'error');
        return;
      }
      const candidate = candidateDariForm(nilai);
      state.data.push(candidate);
      els.addForm.reset();
      segarkan('Record ' + candidate.id + ' ditambahkan dengan status ' + candidate.status + '.', candidate.status === 'VALID' ? 'ok' : 'warn');
    });

    els.resetForm.addEventListener('click', () => {
      els.addForm.reset();
      pesan('Form dikosongkan.', 'info');
    });

    els.resetButton.addEventListener('click', () => {
      state.data = datasetAwal();
      segarkan('Dataset awal 30 record dimuat ulang.', 'ok');
    });

    els.dataBody.addEventListener('click', (event) => {
      const tombol = event.target.closest('button[data-id]');
      if (!tombol) {
        return;
      }
      const id = tombol.dataset.id;
      state.data = state.data.filter((c) => c.id !== id);
      segarkan('Record ' + id + ' dihapus. Skor dan ranking dihitung ulang.', 'ok');
    });

    els.searchForm.addEventListener('submit', (event) => {
      event.preventDefault();
      const query = trim(els.searchInput.value);
      if (query === '') {
        pesan('Kata kunci pencarian tidak boleh kosong.', 'error');
        return;
      }
      const mode = els.searchMode.value;
      const found = mode === 'id' ? cariById(state.scored, query) : cariByLab(state.scored, query);
      renderHasilCari(found, mode, query);
      pesan(found ? 'Data ditemukan.' : 'Data tidak ditemukan.', found ? 'ok' : 'warn');
    });

    segarkan('Dataset awal 30 record dimuat. Skor hanya dihitung dari record VALID.', 'ok');
  }

  const engine = {
    HEADER,
    LAB_DIKENAL,
    parseDataset,
    datasetAwal,
    klasifikasi,
    candidateDariForm,
    scoreDataset,
    buildRanking,
    cariById,
    cariByLab,
    ringkasan,
    formatSkor,
    formatAngka,
    formatMentah
  };

  global.K12Engine = engine;

  if (typeof document !== 'undefined') {
    document.addEventListener('DOMContentLoaded', init);
  }
})(typeof window !== 'undefined' ? window : globalThis);
