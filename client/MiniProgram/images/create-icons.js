const fs = require('fs');
const path = require('path');

const icons = ['lottery', 'lottery-active', 'history', 'history-active', 'settings', 'settings-active'];
const dir = __dirname;

const pngHeader = Buffer.from([
  0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A,
  0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
  0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x30,
  0x08, 0x06, 0x00, 0x00, 0x00, 0x57, 0x02, 0xF9,
  0x87
]);

const pngFooter = Buffer.from([
  0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44,
  0xAE, 0x42, 0x60, 0x82
]);

const rawData = Buffer.alloc(48 * 48 * 4, 0);

icons.forEach(name => {
  let r = 0, g = 0, b = 0;
  if (name.includes('active')) {
    r = 255; g = 107; b = 53;
  } else {
    r = 102; g = 102; b = 102;
  }
  
  for (let i = 0; i < rawData.length; i += 4) {
    rawData[i] = r;
    rawData[i + 1] = g;
    rawData[i + 2] = b;
    rawData[i + 3] = 255;
  }

  const crc32 = (buf) => {
    let crc = 0xFFFFFFFF;
    const table = [];
    for (let n = 0; n < 256; n++) {
      let c = n;
      for (let k = 0; k < 8; k++) {
        c = (c & 1) ? (0xEDB88320 ^ (c >>> 1)) : (c >>> 1);
      }
      table[n] = c;
    }
    for (let i = 0; i < buf.length; i++) {
      crc = table[(crc ^ buf[i]) & 0xFF] ^ (crc >>> 8);
    }
    return (crc ^ 0xFFFFFFFF) >>> 0;
  };

  const ihdr = Buffer.from([0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x30, 0x08, 0x06, 0x00, 0x00, 0x00]);
  const ihdrCrc = Buffer.alloc(4);
  ihdrCrc.writeUInt32BE(crc32(ihdr));

  const raw = Buffer.concat([Buffer.from([0x08, 0xD7, 0x63, 0x60]), rawData]);
  const idatLen = Buffer.alloc(4);
  idatLen.writeUInt32BE(rawData.length + 5);
  const idat = Buffer.from([0x49, 0x44, 0x41, 0x54]);
  const idatCrc = Buffer.alloc(4);
  idatCrc.writeUInt32BE(crc32(Buffer.concat([idat, raw])));

  const png = Buffer.concat([
    pngHeader, ihdrCrc,
    idatLen, idat, raw, idatCrc,
    pngFooter
  ]);

  fs.writeFileSync(path.join(dir, `${name}.png`), png);
  console.log(`Created ${name}.png`);
});

console.log('All icons created!');