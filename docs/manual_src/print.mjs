// Печать HTML в PDF через Chrome DevTools Protocol: так можно добавить номера страниц.
import { spawn } from "node:child_process";
import { writeFileSync, mkdtempSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

const [, , input, output] = process.argv;
const port = 9333;
const profile = mkdtempSync(join(process.env.TMPDIR || tmpdir(), "chrome-"));
const chrome = spawn("google-chrome", ["--headless=new", "--disable-gpu", "--no-sandbox",
  `--remote-debugging-port=${port}`, `--user-data-dir=${profile}`, "about:blank"], { stdio: "ignore" });

const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let target;
for (let i = 0; i < 300 && !target; i++) {
  try {
    const list = await (await fetch(`http://127.0.0.1:${port}/json`)).json();
    target = list.find((t) => t.type === "page");
  } catch { /* Chrome ещё не поднялся */ }
  // страница появляется не сразу, даже когда порт уже отвечает
  if (!target) await sleep(100);
}
const ws = new WebSocket(target.webSocketDebuggerUrl);
await new Promise((r) => ws.addEventListener("open", r));
let id = 0;
const pending = new Map();
const events = [];
ws.addEventListener("message", (m) => {
  const msg = JSON.parse(m.data);
  if (msg.id && pending.has(msg.id)) { pending.get(msg.id)(msg); pending.delete(msg.id); }
  else events.push(msg.method);
});
const send = (method, params = {}) => new Promise((resolve, reject) => {
  const my = ++id;
  pending.set(my, (msg) => (msg.error ? reject(new Error(JSON.stringify(msg.error))) : resolve(msg.result)));
  ws.send(JSON.stringify({ id: my, method, params }));
});

await send("Page.enable");
await send("Page.navigate", { url: "file://" + input });
while (!events.includes("Page.loadEventFired")) await sleep(100);
await send("Runtime.evaluate", { expression: "document.fonts.ready", awaitPromise: true });
const footer = `<div style="width:100%;font:8pt 'Liberation Sans',sans-serif;color:#5b6270;padding:0 17mm;display:flex;justify-content:space-between">
  <span>Электронная таблица в терминале · методическое пособие</span>
  <span><span class="pageNumber"></span> / <span class="totalPages"></span></span></div>`;
const { data } = await send("Page.printToPDF", {
  printBackground: true, preferCSSPageSize: true, displayHeaderFooter: true,
  headerTemplate: "<div></div>", footerTemplate: footer,
});
writeFileSync(output, Buffer.from(data, "base64"));
ws.close();
chrome.kill();
