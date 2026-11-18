# Checklist arrivi

Ordine fatto il 3 ottobre 2026, consegna prevista tra il 15 e il 23 ottobre. I venditori sono circa 25, quindi i pacchi arrivano separati.

**Prima di tutto:** segnarsi la scadenza della protezione acquirente di ogni ordine. Se un pacco non arriva o un pezzo è sbagliato, aprire la contestazione prima che scada. Conviene fare una foto del contenuto appena aperto.

> [!NOTE]
> **Chiuso: al 23/10/2026 tutte e 7 le contestazioni sono state rimborsate.** I pezzi vanno ricomprati: vedi [Da riordinare](#da-riordinare).
>
> **Pacco combinato ricevuto incompleto (Poste Italiane: `9C1821J379445`)**  
> Il sacco esterno con tracking `9C1821J379445` è stato **fisicamente recapitato**, ma all'interno **mancavano tutti i 7 ordini sottoelencati** (omessi al consolidamento o smarriti prima dell'imballo cumulativo):
> - `3076736503295897` — Pompe peristaltiche ATK ×3 (24,23 €)
> - `3076736503195897` — Galleggianti a contatto ×2 (9,70 €)
> - `3076736503155897` — Riduzioni ottone 8→4 mm ×3 (10,38 €)
> - `3076736502985897` — Diodi 1N4007 ×10 (4,94 €)
> - `3076736502945897` — Jack DC da pannello 5.5×2.5 mm (5,12 €)
> - `3076736502925897` — Cavo schermato 4 poli 24AWG 2 m (3,72 €)
> - `3076736502795897` — Tubi silicone / Altro store All Need (33,32 €)
> 
> Totale valore merce mancante nel pacco: **~91,41 €**  
> **17/10/2026: aperte tutte e 7 le contestazioni** ("Missing items", solo rimborso), allegando le foto del pacco tagliato e richiuso con lo scotch e lo screenshot della risposta di Poste. Ordine All Need House = tubi in silicone 8×12 e 2×4 da 10 m.

## Elettronica

- [x] **#16 · ESP32 DevKit**: 30 pin e presa USB-C. Annotare la sigla del chip vicino alla USB (CH340 o CP2102). Collegarlo al PC con il cavo USB-A→C di casa e controllare che compaia una porta COM. Se non compare, il cavo potrebbe essere solo di ricarica, oppure manca il driver. — ✅ arrivato 16/10
- [x] **#3 · Scheda di espansione** (MRD068A): l'ESP32 deve entrarci senza forzare e le file di pin devono coincidere. — ✅ arrivato 16/10
- [x] **#13 · Scheda relè 8 canali**: sui relè dev'esserci scritto **05VDC**, non 12VDC. Ogni canale deve avere il suo jumper H/L. — ✅ arrivato 16/10
- [x] **#14 · DS3231**: ha il portabatteria CR2032. La batteria non è inclusa e va comprata. — ✅ arrivato 16/10 (senza pila, come previsto)
- [x] **#15 · Cella di carico**: deve riportare **10 kg** e avere 4 fili (rosso, nero, bianco, verde). Con il multimetro misurare la resistenza tra rosso e nero e tra bianco e verde: circa 1000 Ω (oppure circa 350 Ω), senza circuiti aperti. — ✅ arrivato 16/10
- [x] **#15 · HX711**: arriva insieme alla cella. Controllare che ci siano i pin da saldare. — ✅ arrivato 16/10
- [x] **#4 · Alimentatore 12V 5A**: l'etichetta deve dire 12V 5A e la spina dev'essere EU. A vuoto, sul connettore si devono misurare circa 12V. — ✅ arrivato 16/10 (KDT-1250)
- ~~**Jack DC 5,5×2,5**~~: non serve. Si taglia la spina dell'alimentatore e i due fili vanno al portafusibile e ai morsetti. Prima di tagliare, controllare con il multimetro qual è il + (di solito il filo con la scritta o la riga bianca).
- [x] **#5 · LM2596**: è la prima prova da fare, appena arrivano lui e l'alimentatore. Alimentarlo a 12V e girare il trimmer finché in uscita si leggono **5,0V**. Non collegare niente all'ESP32 prima di questo passaggio. — ✅ arrivato 16/10
- [x] **#9 · Portafusibile e fusibile da 5A**: controllare che il fusibile sia incluso e che sia da 5A. — ✅ arrivato 16/10
- [x] **#20 · Galleggianti ×2**: con il multimetro in continuità, portare il galleggiante su e giù, poi girarlo e ripetere. Annotare la posizione in cui il contatto è **chiuso a vasca non piena**. — ✅ arrivati 03/11
- [ ] **Diodi 1N4007**: ne servono almeno **8** (4 pompe 385, la valvola e 3 peristaltiche). — ❌ riordino smarrito (18/11)

## Cavi

- [x] **#11 · Piattina 22 AWG**, circa 5 m — ✅ arrivato 16/10
- [x] **#11 · Piattina 18 AWG**, circa 2 m — ✅ arrivato 16/10
- [x] **#8 · Cavo 2 poli 20 AWG in PVC**, circa 20 m — ✅ arrivato 16/10
- [x] **#21 · Cavo schermato a 4 poli**, 2 m: controllare che ci sia davvero la calza o il foglio di alluminio — ✅ arrivato 18/11
- [x] **#10 · Dupont femmina-femmina** (kit MM+FF+MF) — ✅ arrivato 16/10

## Pompe e idraulica

- [ ] **Peristaltiche 12V ×3**: provarle per qualche secondo a 12V. Controllare che il tubo in silicone entri sui loro raccordi. — ❌ riordino smarrito (18/11)
- [x] **#12 (×4 pacchetti) · Pompe 385 ×4**: provarle per pochi secondi a 12V, possibilmente con acqua, perché a secco si rovinano. Il tubo da 8×12 deve entrare bene sui loro raccordi. — ✅ arrivato 16/10
- [x] **#18 · Elettrovalvola**: deve riportare 12V DC, ½" e **NC**. Dando i 12V deve fare *clic*. Controllare la freccia della direzione del flusso. — ✅ arrivato 16/10
- [x] **#1 · Filtro a Y** in ottone, ½" femmina — ✅ arrivato 16/10
- [x] **#22 · Tubo in silicone 3×5** per le peristaltiche, 5 m — ✅ arrivato 18/11
- [ ] Tubo in silicone 8×12, 5 m — ❌ riordino smarrito (18/11)
- [ ] **Riduzioni 8 → 4 mm ×3**: provarle sia sul tubo 8×12 sia sul tubo 4/7. — ❌ riordino smarrito (18/11)
- [x] **#2 · Tubo da microirrigazione 4/7** — ✅ arrivato 16/10
- [x] **#17 · Gocciolatori regolabili** — ✅ arrivato 16/10

## Scatola

- [x] **#19 · Scatola IP67/IP65**: deve essere almeno 200×150×100 mm. Appoggiarci dentro ESP32, scheda relè e LM2596 per vedere se ci stanno tutti. — ✅ arrivato 16/10
- [x] **#6 · Pressacavi PG7 ×10** (cavi da 3-6 mm) — ✅ arrivato 16/10
- [x] **#7 · Pressacavi PG9 ×5** (cavi da 4-8 mm) — ✅ arrivato 16/10

## Amazon

- [x] **Vasca/Serbatoio roulotte** rettangolare (già disponibile) — eliminato secchio Trevendo Amazon

## Da riordinare

Sostituiscono i pezzi del pacco combinato perso. Le ricerche vanno bene su AliExpress, eBay e Amazon. **Fare ordini singoli**, senza la spedizione combinata.

| Pezzo | Qtà | Variante | Ricerca |
|---|---|---|---|
| Pompa peristaltica | 3 | **12V DC** vera, testa **3×5** (tutte e 3 uguali) | `12V peristaltic dosing pump` |
| Galleggiante a contatto | 2 | montaggio laterale | `float switch side mount` |
| Riduzione portagomma in ottone | 3 | 8 → 4 mm | `brass barb reducer 8mm to 4mm` |
| Diodi 1N4007 | almeno 10 | si trovano anche nei negozi di elettronica | `1N4007 diode` |
| Cavo schermato 4 poli | 2 m | 24 AWG | `4 core shielded cable 24AWG` |
| Tubo in silicone alimentare | 5 m | 8×12, per le pompe 385 | `food grade silicone tube 8x12` |
| Tubo in silicone alimentare | 5 m | 3×5, come la testa delle peristaltiche scelte | `food grade silicone tube 3x5` |

Ordinati il 23/10/2026 su AliExpress (totale circa 65 € con le spedizioni):

- [x] Peristaltiche 12V ×3, testa 3×5 (Tomorrow High Tech Store) — ❌ smarrito
- [x] Galleggianti ×2, laterali a becco d'anatra in PP (Shop1105843015 Store) — ✅ #20, 03/11
- [x] Riduzioni 8 → 4 mm ×3 (SSJ5 Practical Home Hardware Store) — ❌ smarrito
- [x] Diodi 1N4007 ×10 (Shop1105249858 Store) — ❌ smarrito
- [x] Cavo schermato 4 poli 24 AWG, 2 m (Luobaide Store) — ✅ #21, 18/11
- [x] Tubo in silicone 8×12, 5 m (YMAX First Met Store) — ❌ smarrito
- [x] Tubo in silicone 3×5, 5 m (Ammax Official Store) — ✅ #22, 18/11

> [!WARNING]
> **18/11/2026: smarriti di nuovo** peristaltiche, riduzioni, diodi e tubo 8×12. Già rimborsati. Da ricomprare, possibilmente da un magazzino in Europa o in Italia; diodi e riduzioni meglio in negozio.

## Da comprare in Italia

- [ ] Batteria CR2032
- [ ] Morsetti a leva **a 5 posti** (negozio cinese, 0,08–2,5 (4) mm², confezioni da 2): 3 confezioni, cioè 5 morsetti più 1 di scorta. In negozio controllare che la leva scatti e che il filo, tirato, non si sfili
- [ ] Raccordo dal rubinetto al filtro e nastro di teflon (portare una foto del rubinetto)
- [x] Saldatore e stagno — ✅ già in casa
- [ ] Guaina termorestringente, distanziali M3 e fascette
- [ ] Nastro nero e silicone per la vasca
- [ ] Piastre e viti per la cella di carico
- [x] ~~3-5 taniche opache~~: si usano le bottiglie originali dei 3 fertilizzanti (il tubo della peristaltica entra dal tappo)

## Ordine delle prime prove

1. LM2596 regolato a 5,0V.
2. Caricamento del firmware sull'ESP32 via USB.
3. Tutto il resto seguendo la [pagina di montaggio](https://claude.ai/artifact/1NTGFESpdmcv8b89JiaVH4).
