# Checklist arrivi

Ordine fatto il 3 ottobre 2026, consegna prevista tra il 15 e il 23 ottobre. I venditori sono circa 25, quindi i pacchi arrivano separati.

**Prima di tutto:** segnarsi la scadenza della protezione acquirente di ogni ordine. Se un pacco non arriva o un pezzo è sbagliato, aprire la contestazione prima che scada. Conviene fare una foto del contenuto appena aperto.

## Elettronica

- [ ] **ESP32 DevKit**: 30 pin e presa USB-C. Annotare la sigla del chip vicino alla USB (CH340 o CP2102). Collegarlo al PC con il cavo USB-A→C di casa e controllare che compaia una porta COM. Se non compare, il cavo potrebbe essere solo di ricarica, oppure manca il driver.
- [ ] **Scheda di espansione**: l'ESP32 deve entrarci senza forzare e le file di pin devono coincidere.
- [ ] **Scheda relè 8 canali**: sui relè dev'esserci scritto **05VDC**, non 12VDC. Ogni canale deve avere il suo jumper H/L.
- [ ] **DS3231**: ha il portabatteria CR2032. La batteria non è inclusa e va comprata.
- [ ] **Cella di carico**: deve riportare **10 kg** e avere 4 fili (rosso, nero, bianco, verde). Con il multimetro misurare la resistenza tra rosso e nero e tra bianco e verde: circa 1000 Ω (oppure circa 350 Ω), senza circuiti aperti.
- [ ] **HX711**: arriva insieme alla cella. Controllare che ci siano i pin da saldare.
- [ ] **Alimentatore 12V 5A**: l'etichetta deve dire 12V 5A e la spina dev'essere EU. A vuoto, sul connettore si devono misurare circa 12V.
- [ ] **Jack DC 5,5×2,5**: infilare la spina dell'alimentatore. Se balla, la spina è da 2,1 e non è compatibile: in quel caso si taglia la spina e si usano i morsetti.
- [ ] **LM2596**: è la prima prova da fare, appena arrivano lui e l'alimentatore. Alimentarlo a 12V e girare il trimmer finché in uscita si leggono **5,0V**. Non collegare niente all'ESP32 prima di questo passaggio.
- [ ] **Portafusibile e fusibile da 5A**: controllare che il fusibile sia incluso e che sia da 5A.
- [ ] **Galleggianti ×2**: con il multimetro in continuità, portare il galleggiante su e giù, poi girarlo e ripetere. Annotare la posizione in cui il contatto è **chiuso a vasca non piena**.
- [ ] **Diodi 1N4007**: ne servono almeno **8** (4 pompe 385, la valvola e 3 peristaltiche).

## Cavi

- [ ] Piattina 22 AWG, circa 5 m
- [ ] Piattina 18 AWG, circa 2 m
- [ ] Cavo 2 poli 20 AWG in PVC, circa 20 m
- [ ] Cavo schermato a 4 poli, 1-2 m: controllare che ci sia davvero la calza o il foglio di alluminio
- [ ] Dupont femmina-femmina

## Pompe e idraulica

- [ ] **Peristaltiche ATK ×3**: provarle per qualche secondo a 12V. Girano più lente perché sono da 21,6V, ed è normale: si calibrano poi. Controllare che il tubo da 2×4 entri sui loro raccordi.
- [ ] **Pompe 385 ×4**: provarle per pochi secondi a 12V, possibilmente con acqua, perché a secco si rovinano. Il tubo da 8×12 deve entrare bene sui loro raccordi.
- [ ] **Elettrovalvola**: deve riportare 12V DC, ½" e **NC**. Dando i 12V deve fare *clic*. Controllare la freccia della direzione del flusso.
- [ ] **Filtro a Y** in ottone, ½" femmina
- [ ] Tubo in silicone 2×4, 10 m
- [ ] Tubo in silicone 8×12, 10 m
- [ ] **Riduzioni 8 → 4 mm ×3**: provarle sia sul tubo 8×12 sia sul tubo 4/7.
- [ ] Tubo da microirrigazione 4/7
- [ ] Gocciolatori regolabili

## Scatola

- [ ] **Scatola IP65**: deve essere almeno 200×150×100 mm. Appoggiarci dentro ESP32, scheda relè e LM2596 per vedere se ci stanno tutti.
- [ ] Pressacavi: 10 PG7 e 5 PG9

## Amazon

- [ ] Secchio Trevendo da 5 L

## Da comprare in Italia

- [ ] Batteria CR2032
- [ ] 5 morsetti Wago 221 a 5 posti
- [ ] Raccordo dal rubinetto al filtro e nastro di teflon (portare una foto del rubinetto)
- [ ] Saldatore e stagno, se mancano
- [ ] Guaina termorestringente, distanziali M3 e fascette
- [ ] Nastro nero e silicone per il secchio
- [ ] Piastre e viti per la cella di carico
- [ ] 3-5 taniche opache per i concentrati

## Ordine delle prime prove

1. LM2596 regolato a 5,0V.
2. Caricamento del firmware sull'ESP32 via USB.
3. Tutto il resto seguendo la [pagina di montaggio](https://claude.ai/artifact/1NTGFESpdmcv8b89JiaVH4).
