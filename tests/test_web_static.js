const fs = require('node:fs');
const path = require('node:path');

const root = path.resolve(__dirname, '..');
const checks = [];

function file(rel) {
  return path.join(root, rel);
}

function baca(rel) {
  return fs.readFileSync(file(rel), 'utf8');
}

function cek(nama, fn) {
  try {
    fn();
    checks.push({ nama, status: 'PASS', alasan: '' });
  } catch (error) {
    checks.push({ nama, status: 'FAIL', alasan: error.message });
  }
}

function harus(condition, pesan) {
  if (!condition) {
    throw new Error(pesan);
  }
}

cek('Berkas web utama tersedia dan tidak kosong', () => {
  ['web/index.html', 'web/style.css', 'web/app.js',
    'docs/index.html', 'docs/style.css', 'docs/app.js'].forEach((rel) => {
    harus(fs.existsSync(file(rel)), rel + ' tidak ada');
    harus(fs.statSync(file(rel)).size > 0, rel + ' kosong');
  });
});

cek('Salinan docs identik dengan web', () => {
  ['index.html', 'style.css', 'app.js'].forEach((nama) => {
    const a = fs.readFileSync(file('web/' + nama));
    const b = fs.readFileSync(file('docs/' + nama));
    harus(Buffer.compare(a, b) === 0, nama + ' berbeda antara web/ dan docs/');
  });
});

cek('HTML memuat aset lokal dan bukan CDN/API eksternal', () => {
  ['web/index.html', 'docs/index.html'].forEach((rel) => {
    const html = baca(rel);
    harus(/href="style\.css"/.test(html), rel + ' tidak menautkan style.css lokal');
    harus(/src="app\.js"/.test(html), rel + ' tidak menautkan app.js lokal');
    harus(!/https?:\/\//i.test(html), rel + ' memuat URL eksternal');
    harus(!/<script[^>]+src=["']\/\//i.test(html), rel + ' memuat script protokol-relatif');
  });
});

cek('Elemen DOM yang dipakai app.js tersedia', () => {
  const html = baca('web/index.html');
  const ids = [
    'summaryCards', 'statusMessage', 'dataBody', 'rankingBody', 'addForm',
    'searchForm', 'searchMode', 'searchInput', 'searchResult', 'resetButton',
    'resetForm'
  ];
  ids.forEach((id) => {
    harus(new RegExp('id="' + id + '"').test(html), 'id ' + id + ' tidak ada');
  });
});

cek('Form tambah memuat seluruh field sesuai engine', () => {
  const html = baca('web/index.html');
  ['id', 'nama_lab', 'pemohon', 'slot_tersedia', 'kesesuaian_waktu',
    'durasi_jam', 'kesesuaian_fasilitas', 'kapasitas_orang',
    'prioritas_level'].forEach((nama) => {
    harus(new RegExp('name="' + nama + '"').test(html), 'field ' + nama + ' tidak ada');
  });
  harus(/novalidate/.test(html), 'form tambah harus memakai novalidate agar status dapat diuji');
});

cek('app.js mengekspos K12Engine dan fungsi demo utama', () => {
  const js = baca('web/app.js');
  ['K12Engine', 'selectionSort', 'cariById', 'cariByLab', 'scoreDataset',
    'buildRanking', 'datasetAwal', 'candidateDariForm'].forEach((nama) => {
    harus(js.includes(nama), 'simbol ' + nama + ' tidak ada');
  });
  harus(!/https?:\/\//i.test(js), 'app.js memuat URL eksternal');
});

cek('CSS tidak memuat font atau aset eksternal', () => {
  const css = baca('web/style.css');
  harus(!/https?:\/\//i.test(css), 'style.css memuat URL eksternal');
  harus(!/@import/i.test(css), 'style.css memakai @import');
});

const gagal = checks.filter((c) => c.status === 'FAIL');
checks.forEach((c) => {
  console.log('[' + c.status + '] ' + c.nama + (c.alasan ? ' — ' + c.alasan : ''));
});
console.log('');
console.log('Ringkasan web static: ' + (checks.length - gagal.length) + '/' + checks.length + ' PASS, ' + gagal.length + ' FAIL');

if (gagal.length > 0) {
  process.exitCode = 1;
}
