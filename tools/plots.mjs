// Writes rplots.blood from Substance's own code, so that a plot is drawn and recoloured the same in both:
//   node tools/plots.mjs FOLDER   (a checkout of Substance, by default ../substance; Node 22.13 or newer)
import { readFileSync, writeFileSync, existsSync } from 'node:fs';
import { stripTypeScriptTypes } from 'node:module';

const from = process.argv[2] ?? '../substance';
if (!existsSync(`${from}/src/lib/plotSvg.ts`)) { console.error(`There is no Substance in ${from}.`); process.exit(1); }

/** A file of Substance as a function that answers `names`. What it takes from other files comes from `given`. */
function part(path, names, given = '') {
  const code = stripTypeScriptTypes(readFileSync(`${from}/${path}`, 'utf8'), { mode: 'transform' })
    .replace(/^"use client";\n/, '')
    .replace(/^import [\s\S]*?;\n/gm, '')
    .replace(/^export (?=const|function|async)/gm, '');
  if (/^(?:import|export)\b/m.test(code)) throw new Error(`${path} has an import or export that isn't known.`);
  return `(() => {\n${given}${code}\nreturn { ${names} };\n})()`;
}
const run = (code, what) => new Function(`return ${code}`)()[what];
/** Replaces a piece that has to be there. */
function swap(text, old, now) {
  if (text.split(old).length !== 2) throw new Error(`Substance changed: ${old}`);
  return text.replace(old, () => now);
}

const look = part('convex/docStyleConfig.ts', 'resolveStyle, DEFAULT_DOC_STYLE');
const svg = part('src/lib/plotSvg.ts', 'colourMatcher, markPlot, plotMark, recolourPlot, plotStyleNote');
const plots = part('src/lib/plots.ts', 'svgToPng, plotInDesign, MAX_SVG_BYTES', 'const { colourMatcher, markPlot, plotMark, recolourPlot } = svg;\n');

const { resolveStyle, DEFAULT_DOC_STYLE, note } = new Function(`const a = ${look}, b = ${svg}; return { ...a, note: b.plotStyleNote };`)();
const light = resolveStyle(DEFAULT_DOC_STYLE, 'light');

const device = run(part('src/lib/plotDevice.ts', 'PLOT_DEVICE_SETUP', 'const WEBR_PLOT_PACKAGES = [];\n').replaceAll('import.meta.url', '""'), 'PLOT_DEVICE_SETUP');
let style = run(part('src/lib/rStyle.ts', 'rStyleCode', 'const PLOT_SIZE = {}, plotSize = null, wantsInteractive = null;\n'), 'rStyleCode')(light, 'r');
// Variables of the pages stay apart from it, and ggplot2 isn't loaded for code that doesn't use it.
style = swap(style, '}, envir = globalenv())', '}, envir = as.environment("substance"))');
style = swap(style, 'options(substance.plot.zoom = .apply)\n  .apply()', `.zoom <- 1
  there <- function() "ggplot2" %in% loadedNamespaces()
  options(substance.plot.zoom = function(zoom) { .zoom <<- zoom; if (there()) .apply(zoom) })
  if (there()) .apply() else setHook(packageEvent("ggplot2", "onLoad"), function(...) .apply(.zoom))`);

const script = `const look = ${look};
const svg = ${svg};
const plots = ${plots};
const { resolveStyle, DEFAULT_DOC_STYLE } = look;
/** The design that R draws in. */
export const LIGHT = resolveStyle(DEFAULT_DOC_STYLE, 'light');
export const MOST = plots.MAX_SVG_BYTES;
export const mark = (text) => svg.markPlot(text, LIGHT);
export const base64 = (blob) => new Promise((done, fail) => {
  const reader = new FileReader();
  reader.onload = () => done(reader.result.slice(reader.result.indexOf(',') + 1));
  reader.onerror = () => fail(reader.error);
  reader.readAsDataURL(blob);
});
/** The design a plot is in, by its mark, for a light or a dark page. */
function design(key, mode) {
  const [preset, chartFont, gridlines, textSize, , ...own] = key.split('/');
  const accent = own.length % 2 ? own.shift() : undefined;
  return resolveStyle({ preset, chartFont, gridlines, textSize, accent, paper: own[0], ink: own[1] }, mode);
}
/** A plot's picture for a light or a dark page, as a PNG in base64. */
export async function face(text, mode) {
  const found = svg.plotMark(text);
  const now = found ? (await plots.plotInDesign(text, design(found.key, mode))) ?? text : text;
  const root = /<svg\\b[^>]*\\bviewBox=(['"])\\s*0[\\s,]+0[\\s,]+([\\d.]+)[\\s,]+([\\d.]+)\\s*\\1[^>]*>/.exec(now);
  if (!root) return base64(await plots.svgToPng(new Blob([now], { type: 'image/svg+xml' })));
  const w = Number(root[2]), h = Number(root[3]);
  // WebKit draws a plot before the fonts inside it are there, and leaves its words out. So a letter of each
  // font stands in a strip under the plot, and the plot is drawn again until all of them are seen.
  const fonts = ['Inter', 'Newsreader'].filter((f) => now.includes('font-family: "' + f + '"')).flatMap((f) => (/font-weight: (?:bold|[67]00)/.test(now) ? [[f, 400], [f, 700]] : [[f, 400]]));
  const strip = 24;
  const open = root[0].replace(/\\s(?:width|height|viewBox)=(['"]).*?\\1/g, '').replace('<svg', \`<svg width="\${w}" height="\${h + strip}" viewBox="0 0 \${w} \${h + strip}"\`);
  const end = now.lastIndexOf('</svg>');
  const letters = fonts.map(([f, weight], i) => \`<text x="\${i * 24 + 2}" y="\${h + 19}" style="font-family:'\${f}';font-weight:\${weight};font-size:20px;fill:#808080">H</text>\`).join('');
  const whole = now.slice(0, root.index) + open + now.slice(root.index + root[0].length, end)
    + \`<rect x="0" y="\${h}" width="\${w}" height="\${strip}" style="fill:#FFFFFF;stroke:none"/>\${letters}</svg>\`;
  const url = URL.createObjectURL(new Blob([whole], { type: 'image/svg+xml' }));
  try {
    const image = new Image();
    image.src = url;
    await image.decode();
    const scale = Math.min(2, 4000 / w, 4000 / h);
    const canvas = document.createElement('canvas'), test = document.createElement('canvas');
    test.width = Math.max(1, fonts.length * 24);
    test.height = strip;
    const seen = test.getContext('2d', { willReadFrequently: true });
    for (let tries = 0; ; tries++) {
      seen.clearRect(0, 0, test.width, strip);
      seen.drawImage(image, 0, -h, w, h + strip);
      const there = fonts.every((_, i) => seen.getImageData(i * 24, 0, 24, strip).data.some((v, k) => k % 4 === 0 && v < 200));
      if (there || tries >= 100) break;
      await new Promise((done) => setTimeout(done, 15));
    }
    canvas.width = Math.round(w * scale);
    canvas.height = Math.round(h * scale);
    canvas.getContext('2d').drawImage(image, 0, 0, w * scale, (h + strip) * scale);
    return base64(await new Promise((done, fail) => canvas.toBlob((blob) => (blob ? done(blob) : fail(new Error('The plot could not be drawn.'))), 'image/png')));
  } finally { URL.revokeObjectURL(url); }
}
`;
for (const text of [script, device, style]) if (text.includes('"###')) throw new Error('This can not stand in a Blood text.');

writeFileSync(new URL('../rplots.blood', import.meta.url), `/// How plots are drawn as SVG, and put in the design for a light or a dark page. Made from Substance by
/// \`tools/plots.mjs\`: change it there, not here.
namespace blocks

/// What a block says about plots that follow the design, in Substance's words: the design they are drawn in.
pub const PLOT_NOTE: str = ${JSON.stringify(note(light.key, true))}

/// Draws plots with svglite: \`.substance_plots_open()\` and \`.substance_plots_close()\`.
pub const PLOT_DEVICE: str = r###"${device}
"###

/// Gives plots the look of the page, for ggplot2 and for R's own.
pub const PLOT_STYLE: str = r###"${style}
"###

/// Recolours a plot and makes a picture of it. The two hidden pages load this.
pub const PLOT_SCRIPT: str = r###"${script}"###
`);
