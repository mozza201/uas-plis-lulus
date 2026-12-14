const assert = require('node:assert/strict');
require('../web/app.js');

const E = globalThis.K12Engine;
const hasil = [];

function catat(nomor, nama, fn) {
  try {
    fn();
    hasil.push({ nomor, nama, status: 'PASS', alasan: '' });
  } catch (error) {
    hasil.push({ nomor, nama, status: 'FAIL', alasan: error.message });
  }
}

function dekat(aktual, harapan, toleransi) {
  const beda = Math.abs(Number(aktual) - Number(harapan));
  assert.ok(beda <= (toleransi == null ? 0.005 : toleransi),
    'nilai ' + aktual + ' berbeda dari ' + harapan + ' (delta ' + beda + ')');
}

function cariRanking(ranking, id) {
  const item = ranking.find((c) => c.id === id);
  assert.ok(item, 'ID ' + id + ' tidak ada di ranking');
  return item;
}

function candidateValid(id, nilai) {
  const dasar = {
    id: id,
    nama_lab: 'Lab Komputasi A',
    pemohon: 'Kegiatan Uji',
    slot_tersedia: 6,
    kesesuaian_waktu: 60,
    durasi_jam: 2,
    kesesuaian_fasilitas: 60,
    kapasitas_orang: 30,
    prioritas_level: 2,
    data_origin: 'SYNTHETIC',
    seed: 42
  };
  return E.klasifikasi(Object.assign(dasar, nilai || {}));
}

const data = E.datasetAwal();
const scored = E.scoreDataset(data);
const ranking = E.buildRanking(scored);

catat('D1', 'Dataset web 30 record dan seluruhnya VALID', () => {
  assert.equal(data.length, 30);
  assert.equal(scored.length, 30);
  assert.equal(scored.filter((c) => c.status === 'VALID').length, 30);
  assert.equal(new Set(data.map((c) => c.id)).size, 30);
});

catat('V1', 'LAB-001 M1=98.67, M2=99.10, S=98.88, peringkat 1', () => {
  const c = cariRanking(ranking, 'LAB-001');
  assert.equal(E.formatSkor(c.m1), '98.67');
  assert.equal(E.formatSkor(c.m2), '99.10');
  assert.equal(E.formatSkor(c.skor_akhir), '98.88');
  assert.equal(c.peringkat, 1);
  dekat(c.m1, 98.67);
  dekat(c.m2, 99.10);
  dekat(c.skor_akhir, 98.88);
});

catat('V2', 'LAB-020 M1=79.59, M2=79.62, S=79.60, peringkat 2', () => {
  const c = cariRanking(ranking, 'LAB-020');
  assert.equal(E.formatSkor(c.m1), '79.59');
  assert.equal(E.formatSkor(c.m2), '79.62');
  assert.equal(E.formatSkor(c.skor_akhir), '79.60');
  assert.equal(c.peringkat, 2);
  dekat(c.m1, 79.59);
  dekat(c.m2, 79.62);
  dekat(c.skor_akhir, 79.60);
});

catat('V3', 'LAB-003 M1=57.83, M2=68.46, S=63.15, peringkat 9', () => {
  const c = cariRanking(ranking, 'LAB-003');
  assert.equal(E.formatSkor(c.m1), '57.83');
  assert.equal(E.formatSkor(c.m2), '68.46');
  assert.equal(E.formatSkor(c.skor_akhir), '63.15');
  assert.equal(c.peringkat, 9);
  dekat(c.m1, 57.83);
  dekat(c.m2, 68.46);
  dekat(c.skor_akhir, 63.15);
});

catat('V4', 'Tie LAB-028 dan LAB-029 pada M1=45.62, M2=56.59, S=51.11; peringkat 18 dan 19', () => {
  const a = cariRanking(ranking, 'LAB-028');
  const b = cariRanking(ranking, 'LAB-029');
  assert.equal(E.formatSkor(a.m1), '45.62');
  assert.equal(E.formatSkor(a.m2), '56.59');
  assert.equal(E.formatSkor(a.skor_akhir), '51.11');
  assert.equal(E.formatSkor(b.m1), '45.62');
  assert.equal(E.formatSkor(b.m2), '56.59');
  assert.equal(E.formatSkor(b.skor_akhir), '51.11');
  assert.equal(a.peringkat, 18);
  assert.equal(b.peringkat, 19);
  dekat(a.skor_akhir, b.skor_akhir, 0.0000001);
});

catat('V5', 'LAB-002 M1=3.60, M2=14.00, S=8.80, peringkat 30', () => {
  const c = cariRanking(ranking, 'LAB-002');
  assert.equal(E.formatSkor(c.m1), '3.60');
  assert.equal(E.formatSkor(c.m2), '14.00');
  assert.equal(E.formatSkor(c.skor_akhir), '8.80');
  assert.equal(c.peringkat, 30);
  dekat(c.m1, 3.60);
  dekat(c.m2, 14.00);
  dekat(c.skor_akhir, 8.80);
});

catat('V6', 'Cari ID LAB-001 mengembalikan field yang sama dengan C++', () => {
  const c = E.cariById(scored, 'LAB-001');
  assert.ok(c);
  assert.equal(c.id, 'LAB-001');
  assert.equal(c.nama_lab, 'Lab Komputasi A');
  assert.equal(c.slot_tersedia, 12);
  assert.equal(c.kesesuaian_waktu, 100);
  assert.equal(c.durasi_jam, 1);
  assert.equal(c.kesesuaian_fasilitas, 98);
  assert.equal(c.kapasitas_orang, 60);
  assert.equal(c.prioritas_level, 4);
  assert.equal(c.status, 'VALID');
});

catat('V7', 'Cari nama lab lab robotika tidak peka huruf besar/kecil', () => {
  const c = E.cariByLab(scored, 'lab robotika');
  assert.ok(c);
  assert.equal(c.id, 'LAB-002');
});

catat('V8', 'Cari ID LAB-999 mengembalikan tidak ditemukan', () => {
  assert.equal(E.cariById(scored, 'LAB-999'), null);
});

catat('V9', 'Record dengan field teks kosong berstatus DATA_INCOMPLETE dan tidak diranking', () => {
  const c = E.candidateDariForm({
    id: 'LAB-901', nama_lab: '', pemohon: '', slot_tersedia: '',
    kesesuaian_waktu: '', durasi_jam: '', kesesuaian_fasilitas: '',
    kapasitas_orang: '', prioritas_level: ''
  });
  assert.equal(c.status, 'DATA_INCOMPLETE');
  assert.equal(c.alasan.startsWith('DATA_INCOMPLETE:'), true);
  assert.equal(c.m1, null);
  assert.equal(c.m2, null);
  assert.equal(c.skor_akhir, null);
  const gabungan = E.scoreDataset(scored.concat([c]));
  const rankGabungan = E.buildRanking(gabungan);
  assert.equal(rankGabungan.some((x) => x.id === 'LAB-901'), false);
  assert.equal(E.ringkasan(gabungan).incomplete, 1);
});

catat('V10', 'Record slot_tersedia=13 berstatus INVALID dan tidak diranking', () => {
  const c = candidateValid('LAB-902', { slot_tersedia: 13 });
  assert.equal(c.status, 'INVALID');
  assert.equal(c.alasan.startsWith('INVALID:'), true);
  const gabungan = E.scoreDataset(scored.concat([c]));
  const rankGabungan = E.buildRanking(gabungan);
  assert.equal(rankGabungan.some((x) => x.id === 'LAB-902'), false);
  assert.equal(E.ringkasan(gabungan).invalid, 1);
});

catat('V11', 'Fixture 30 record seragam menghasilkan semua skor 50', () => {
  const seragam = [];
  for (let i = 1; i <= 30; i += 1) {
    seragam.push(candidateValid('UJI-' + String(i).padStart(3, '0')));
  }
  const scoredSeragam = E.scoreDataset(seragam);
  assert.equal(scoredSeragam.length, 30);
  scoredSeragam.forEach((c) => {
    assert.equal(c.status, 'VALID');
    dekat(c.s_slot, 50, 0.0000001);
    dekat(c.s_waktu, 50, 0.0000001);
    dekat(c.s_durasi, 50, 0.0000001);
    dekat(c.s_fasilitas, 50, 0.0000001);
    dekat(c.s_kapasitas, 50, 0.0000001);
    dekat(c.s_prioritas, 50, 0.0000001);
    dekat(c.m1, 50, 0.0000001);
    dekat(c.m2, 50, 0.0000001);
    dekat(c.skor_akhir, 50, 0.0000001);
    assert.equal(E.formatSkor(c.skor_akhir), '50.00');
  });
});

catat('V12', 'Ranking 30 VALID menurun, LAB-001 teratas, LAB-028 sebelum LAB-029', () => {
  assert.equal(E.ringkasan(scored).valid, 30);
  assert.equal(ranking.length, 30);
  assert.equal(ranking[0].id, 'LAB-001');
  for (let i = 0; i + 1 < ranking.length; i += 1) {
    assert.ok(ranking[i].skor_akhir >= ranking[i + 1].skor_akhir,
      'urutan skor tidak menurun pada posisi ' + (i + 1));
    if (ranking[i].skor_akhir === ranking[i + 1].skor_akhir) {
      assert.ok(ranking[i].id < ranking[i + 1].id,
        'tie-break ID tidak menaik pada posisi ' + (i + 1));
    }
  }
  const posisi028 = ranking.findIndex((c) => c.id === 'LAB-028');
  const posisi029 = ranking.findIndex((c) => c.id === 'LAB-029');
  assert.ok(posisi028 + 1 === posisi029, 'LAB-028 harus tepat sebelum LAB-029');
});

const gagal = hasil.filter((h) => h.status === 'FAIL');
hasil.forEach((h) => {
  const ekor = h.status === 'FAIL' ? ' — ' + h.alasan : '';
  console.log('[' + h.status + '] ' + h.nomor + ' ' + h.nama + ekor);
});
console.log('');
console.log('Ringkasan web parity: ' + (hasil.length - gagal.length) + '/' + hasil.length + ' PASS, ' + gagal.length + ' FAIL');

if (gagal.length > 0) {
  process.exitCode = 1;
}
