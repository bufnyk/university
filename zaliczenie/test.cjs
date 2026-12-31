const { chromium } = require('playwright-core');
const assert = require('node:assert/strict');
const path = require('node:path');

(async () => {
    const browser = await chromium.launch({executablePath: process.env.CHROME});
    try {
        const page = await browser.newPage({viewport: {width: 458, height: 440}, deviceScaleFactor: 2});
        page.setDefaultTimeout(10000);
        const woj = page.locator('#DropDownList1');
        const miasto = page.locator('#DropDownList2');
        const wynik = page.locator('#labelkomunikat');
        const przycisk = page.locator('#Button1');
        async function zrzut(nazwa, height) {
            await page.screenshot({path: path.join(__dirname, 'zrzuty', nazwa + '.png'),
                clip: {x: 0, y: 0, width: 458, height}});
        }
        async function lista(pole, nazwa, height) {
            await pole.click();
            await page.waitForTimeout(300);
            await zrzut(nazwa, height);
            await page.keyboard.press('Escape');
        }
        async function zmien(id, ile) {
            await Promise.all([page.waitForNavigation(), woj.selectOption(id)]);
            const miasta = await miasto.locator('option').allTextContents();
            assert.equal(miasta.length, ile);
            assert.equal(new Set(miasta).size, ile);
            assert.equal(await wynik.innerText(), '');
            console.log(id, ile, miasta.slice(0, 3));
        }
        async function sprawdz(nazwa, dl, szer, plik) {
            await miasto.selectOption({label: nazwa});
            assert.equal(await wynik.innerText(), '');
            await Promise.all([page.waitForNavigation(), przycisk.click()]);
            const tekst = await wynik.innerText();
            console.log(tekst);
            assert.equal(tekst, 'Miasto: ' + nazwa + '\nDługość geograficzna: ' + dl +
                '\nSzerokość geograficzna: ' + szer);
            assert.equal(await miasto.locator('option:checked').innerText(), nazwa);
            await zrzut(plik, 305);
        }
        await page.goto(process.env.URL || 'http://127.0.0.1:51761/');
        if (process.argv.includes('--blad')) {
            assert.equal(await wynik.innerText(), 'Błąd komunikacji z bazą danych.');
            assert.equal(await przycisk.isDisabled(), true);
            assert.equal(await page.locator('select option').count(), 0);
            await zrzut('08-blad', 260);
            return;
        }
        assert.equal(await woj.locator('option').count(), 16);
        assert.equal(await miasto.locator('option:checked').innerText(), 'Bielawa');
        await zrzut('01-start', 222);
        await lista(woj, '02-wojewodztwa', 330);
        await zmien('12', 51);
        await miasto.selectOption({label: 'Katowice'});
        await lista(miasto, '03-slaskie', 380);
        await sprawdz('Katowice', '19.020', '50.259', '04-katowice');
        await sprawdz('Gliwice', '18.669', '50.310', '05-gliwice');
        await zmien('6', 31);
        await miasto.selectOption({label: 'Kraków'});
        await lista(miasto, '06-malopolskie', 380);
        await sprawdz('Kraków', '19.959', '50.060', '07-krakow');
        await zmien('12', 51);
    } finally { await browser.close(); }
})().catch(err => {console.error(err); process.exitCode = 1;});
