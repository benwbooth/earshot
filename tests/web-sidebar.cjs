// NODE_PATH=<playwright node_modules> node tests/web-sidebar.cjs http://127.0.0.1:8790
const assert = require("node:assert/strict");
const { chromium } = require("playwright");

(async () => {
  const browser = await chromium.launch({ executablePath: process.env.BROWSER_BIN });
  try {
    const page = await browser.newPage({ viewport: {width: 1280, height: 820} });
    const errors = [];
    page.on("pageerror", error => errors.push(error.message));
    await page.goto(process.argv[2], {waitUntil: "domcontentloaded"});
    const toggle = page.getByRole("button", {name: "Toggle sidebar"});
    const sidebar = page.locator(".sidebar");
    await toggle.waitFor({timeout: 6000});
    const expanded = () => toggle.getAttribute("aria-expanded");
    const fits = async () => assert(await page.evaluate(() =>
      document.documentElement.scrollWidth <= window.innerWidth));
    assert.equal(await expanded(), "true");
    assert(await sidebar.isVisible());
    await fits();
    await toggle.click();
    assert.equal(await expanded(), "false");
    assert(await sidebar.isHidden());
    await page.reload({waitUntil: "domcontentloaded"});
    await toggle.waitFor();
    assert.equal(await expanded(), "false");
    await page.keyboard.press("Control+Alt+s");
    assert.equal(await expanded(), "true");
    assert(await sidebar.isVisible());
    assert((await page.locator(".song-text").boundingBox()).x >= 12);
    await page.setViewportSize({width: 390, height: 820});
    await toggle.waitFor({state: "hidden"});
    assert(await sidebar.isHidden());
    await fits();
    await page.setViewportSize({width: 1280, height: 820});
    await toggle.waitFor();
    assert.equal(await expanded(), "true");
    assert.deepEqual(errors, []);
    console.log("Sidebar click, persistence, shortcut, mobile and desktop layouts passed");
  } finally {
    await browser.close();
  }
})().catch(error => { console.error(error); process.exitCode = 1; });
