# Mașinărie cu reacție în lanț

Am construit această mașinărie Rube Goldberg, controlată de Arduino, la **Perpetuum 2026**, competiția de inginerie de la Politehnica București. Totul pornește când cineva apropie mâna de un senzor. De acolo, fiecare etapă o declanșează pe următoarea: o barieră se ridică, o bilă mare eliberează o bilă mică, dominourile cad, iar ultimul acoperă un senzor de lumină, o mașinuță dărâmă un zid, iar la final un LED clipește și un buzzer redă un sunet de explozie.

- **Rezultat:** locul 6 din 20 de echipe
- **Timp de lucru:** 8 ore
- **Echipa M&Ms:** Miruna Sommer, Monica Manea, Melisa Iliescu
- **Tehnologii:** Arduino Uno, C++, senzor ultrasonic HC-SR04, fotorezistor, servomotor, motor DC cu driver L298N

<img src="media/photos/machine-cover.jpg" alt="Mașinăria terminată" width="460">

---

## Demo

**Din față:** mâna pornește mașinăria și se vede tot traseul, până la zidul dărâmat.

https://github.com/user-attachments/assets/01b3f61f-cf66-4047-982a-133af6895fe5

**Din lateral:** bila mare cade prin gaura din cutie pe cartonul-balanță, care se înclină și eliberează bila mică, care pornește spre dominouri.

https://github.com/user-attachments/assets/08b06c8f-bc28-442b-8333-a4518791761a

---

## Cum funcționează

```mermaid
flowchart LR
    A["Mâna lângă<br/>senzorul ultrasonic"] --> B["Servomotorul<br/>ridică bariera"]
    B --> C["Bila mare cade pe balanța de carton<br/>și eliberează bila mică"]
    C --> C2["Bila mică împinge<br/>dominourile"]
    C2 --> D["Ultimul domino cade<br/>pe fotorezistor"]
    D --> E["Mașinuța pornește<br/>și dărâmă zidul"]
    E --> F["LED-ul clipește<br/>+ sunet de explozie"]
```

Mașinăria alternează etape **electronice**, comandate de Arduino, cu etape **mecanice**, care funcționează doar prin gravitație și contact. Arduino-ul intervine la început, ca să pornească traseul, și spre final, ca să detecteze căderea dominourilor și să ducă reacția mai departe.

| Etapă | Tip | Declanșator | Rezultat |
|:---:|:---:|---|---|
| 1 | electronică | mâna, la 10 cm sau mai aproape | bariera se ridică, bila mare pleacă |
| 2 | mecanică | bila mare cade pe balanța de carton | bila mică este eliberată |
| 3 | mecanică | bila mică | dominourile cad, ultimul acoperă fotorezistorul |
| 4 | electronică | lumină scăzută timp de 300 ms | mașinuța merge 600 ms și dărâmă zidul |
| 5 | electronică | oprirea mașinuței | LED-ul clipește, buzzer-ul redă explozia |

### Etapa 1 · Pornirea

Senzorul ultrasonic HC-SR04 stă pe un bol alb întors, lângă cutie, și măsoară distanța de mai multe ori pe secundă. Când mâna ajunge la **10 cm sau mai aproape**, servomotorul ridică bariera din vârful cutiei, o ține deschisă **1,5 secunde** și o închide la loc. În acest timp, bila mare pleacă.

### Etapa 2 · Cele două bile

Odată eliberată de barieră, bila mare cade printr-o gaură în interiorul cutiei, direct pe un carton care funcționează ca o **balanță**. Sub greutatea bilei, un capăt al cartonului coboară, iar celălalt se ridică și eliberează o bilă mică, ținută până atunci pe o pantă.

### Etapa 3 · Dominourile

Bila mică iese din cutie pe rampa din față și împinge șirul de dominouri. Ultimul domino cade peste fotorezistor și îl acoperă.

### Etapa 4 · Mașinuța

Arduino-ul detectează că lumina a scăzut sub prag și pornește motorul DC prin driverul L298N. Mașinuța merge înainte **600 ms** și dărâmă zidul din bucăți de lemn.

### Etapa 5 · Finalul

LED-ul primit de la sponsorul Hisense clipește de 4 ori, buzzer-ul redă un sunet de „explozie” care coboară din ascuțit în grav, iar la sfârșit LED-ul rămâne aprins.

---

## Hardware

### Componente

| Componentă | Rol |
|---|---|
| Arduino Uno | controlează etapele electronice |
| Senzor ultrasonic HC-SR04 | detectează mâna care pornește mașinăria |
| Servomotor | ridică bariera care ține bila mare |
| Fotorezistor + rezistență (divizor de tensiune) | detectează căderea ultimului domino |
| Motor DC + driver L298N | mișcă mașinuța |
| LED Hisense, pe al doilea canal al L298N | efectul de lumină de la final |
| Buzzer | sunetul de explozie |
| Carton, două bile, dominouri, bucăți de lemn | cutia, balanța, pantele, traseul și zidul |

### Conexiuni

| Pin Arduino | Conectat la | Rol |
|---|---|---|
| D2 | HC-SR04 `TRIG` | trimite impulsul ultrasonic |
| D3 | HC-SR04 `ECHO` | primește ecoul |
| D5 | servomotor | poziția barierei |
| A0 | fotorezistor | nivelul de lumină |
| D9, D4 | L298N `IN1`, `IN2` | sensul motorului |
| D11 (PWM) | L298N `ENA` | viteza motorului |
| D6 | L298N `IN3` | aprinde LED-ul |
| A3 | buzzer | sunetul |

---

## Software

Codul complet este în [`chain_reaction/chain_reaction.ino`](chain_reaction/chain_reaction.ino).

### Arhitectura programului

Programul rulează **o singură dată**, ca o secvență de etape. Fiecare etapă de așteptare este o buclă care nu se termină până nu are loc evenimentul așteptat, așa că nicio etapă nu poate fi sărită. După secvența finală, programul rămâne oprit până la apăsarea butonului RESET.

```mermaid
flowchart TD
    S["setup(): bariera închisă,<br/>pauză 2 s, măsurarea luminii normale"] --> L1{"distanța ≤ 10 cm?"}
    L1 -- nu --> L1
    L1 -- da --> B["deschide bariera 1,5 s"]
    B --> L2{"fotorezistor acoperit<br/>cel puțin 300 ms?"}
    L2 -- nu --> L2
    L2 -- da --> M["mașinuța merge 600 ms"]
    M --> F["LED-ul clipește + sunet,<br/>apoi LED-ul rămâne aprins"]
    F --> R["așteaptă RESET"]
```

Programul afișează fiecare etapă în Serial Monitor (9600 baud), așa că se poate urmări în timp real unde a ajuns mașinăria.

### Măsurarea distanței

Arduino-ul trimite un impuls de 10 µs pe pinul `TRIG`, apoi măsoară cât timp stă pinul `ECHO` pe HIGH. Durata în microsecunde, împărțită la 58, dă distanța în centimetri. `pulseIn` are un timeout de 30 ms: dacă ecoul nu vine în acest timp, funcția de măsurare întoarce 999 (adică „nimic în apropiere”), iar programul nu rămâne blocat.

```cpp
long durata = pulseIn(PIN_ECHO, HIGH, 30000);
if (durata == 0) return 999;   // niciun ecou
return durata / 58;            // distanța în cm
```

### Calibrarea automată a senzorului de lumină

Un prag fix pentru fotorezistor ar fi depins de cât de luminoasă e sala. De aceea, la pornire, Arduino-ul face media a **10 citiri** și reține nivelul de lumină „normal”. Dominoul este considerat căzut când lumina scade sub **jumătate** din această valoare:

```cpp
int prag = (long)luminaNormala * PROCENT_INTUNERIC / 100;   // PROCENT_INTUNERIC = 50
```

Media a 10 citiri se folosește și în timpul funcționării, ca o singură citire cu zgomot să nu fie interpretată greșit.

### Protecția la declanșări false

O umbră sau o mână trecută pe deasupra senzorului ar putea porni mașinuța prea devreme. De aceea fotorezistorul trebuie să rămână acoperit **cel puțin 300 ms la rând**. Dacă lumina revine între timp, numărătoarea o ia de la zero:

```cpp
if (citesteLumina() < prag) {
  if (acoperitDeLa == 0) acoperitDeLa = millis();
  if (millis() - acoperitDeLa >= 300) break;   // dominoul chiar a căzut
} else {
  acoperitDeLa = 0;                             // a fost doar o umbră
}
```

### Controlul mașinuței

Un motor DC are nevoie de mai multă putere ca să pornească decât ca să meargă. În același timp, cu cât mașinuța mergea mai repede, cu atât devia mai tare de la direcție (vezi secțiunea Provocări). Soluția din cod are trei părți:

1. un impuls scurt de pornire: PWM 150 timp de 30 ms;
2. o viteză mică de deplasare: PWM 75 din 255;
3. un drum scurt: motorul se oprește după 600 ms.

```cpp
digitalWrite(PIN_IN1, LOW);
digitalWrite(PIN_IN2, HIGH);     // sensul de mers
analogWrite(PIN_ENA, 150);       // impuls de pornire
delay(30);
analogWrite(PIN_ENA, VITEZA);    // viteza de deplasare (75)
```

### Secvența finală

| Pas | Durată | Ce face programul |
|:---:|---|---|
| 1 | 0,5 s | pauză după oprirea mașinuței |
| 2 | 1,2 s | LED-ul clipește de 4 ori (150 ms aprins, 150 ms stins) |
| 3 | aproximativ 1,1 s | sunetul de explozie |
| 4 | până la RESET | LED-ul rămâne aprins |

Sunetul este generat fără nicio bibliotecă. Pinul buzzer-ului este comutat manual, iar frecvența coboară de la 2000 Hz la 220 Hz, în pași de 20 Hz. La fiecare pas se redau 10 perioade complete, așa că tonurile înalte durează puțin, iar cele joase mai mult, ceea ce dă impresia unei explozii care se stinge.

```cpp
for (int f = 2000; f > 200; f -= 20) {
  for (int k = 0; k < 10; k++) {
    digitalWrite(PIN_BUZZER, HIGH); delayMicroseconds(500000L / f);   // jumătate de perioadă
    digitalWrite(PIN_BUZZER, LOW);  delayMicroseconds(500000L / f);
  }
}
```

### Parametrii de reglaj

Toate valorile pe care le-am ajustat în timpul testelor sunt grupate la începutul fișierului, ca să le putem modifica rapid:

```cpp
const int BARIERA_INCHIS  = 0;      // unghiul servomotorului cu bariera închisă
const int BARIERA_DESCHIS = 90;     // unghiul cu bariera deschisă
const int DISTANTA_MANA_CM = 10;    // distanța de la care pornește mașinăria
const int PROCENT_INTUNERIC = 50;   // sub ce procent din lumina normală a căzut dominoul
const int VITEZA = 75;              // viteza mașinuței (PWM 0–255)
const unsigned long DRUM_MS = 600;  // cât timp merge mașinuța
```

---

## Cum se rulează

1. Deschide `chain_reaction/chain_reaction.ino` în Arduino IDE (biblioteca `Servo` este inclusă).
2. Selectează placa Arduino Uno și încarcă programul.
3. Deschide Serial Monitor la 9600 baud, ca să urmărești etapele.
4. Pregătește traseul: bila mare sus, în spatele barierei, bila mică pe panta ei din cutie, dominourile în șir, mașinuța la start și zidul refăcut. Fotorezistorul trebuie să rămână descoperit.
5. Apasă RESET. După o pauză de 2 secunde, Arduino-ul măsoară lumina normală.
6. Apropie mâna de senzorul ultrasonic.

Pentru încă o rulare, pune totul la loc și reia de la pasul 4.

---

## Provocări

### Direcția mașinuței

Cel mai greu a fost să o facem să meargă cât de cât drept. Nu prea puteam controla direcția în care pleca, așa că a durat mult până am ajuns să lovească zidul de fiecare dată. Direcția i-o dădea bățul roșu prins de ea, pe care l-am tot ajustat, dar era foarte sensibil: o mică îndoire o trimitea în altă parte. Până la urmă am mutat zidul mai aproape, iar în cod am lăsat-o să meargă încet (PWM 75) și doar 600 ms. Cu cât drumul e mai scurt și mai lent, cu atât deviază mai puțin până la zid.

### Sincronizarea etapelor

Partea mecanică nu se comportă niciodată exact la fel de două ori, așa că unghiul barierei, viteza și durata drumului mașinuței au trebuit ajustate până când fiecare etapă a pornit-o sigur pe următoarea.

### Montajul sub presiunea timpului

Multe fire, un singur Arduino și doar 8 ore. Au apărut probleme atât la conexiuni, cât și în cod, pe care a trebuit să le găsim și să le rezolvăm din mers.

---

## Galerie

<table>
<tr>
<td width="50%"><img src="media/photos/inside.jpg" alt="Interiorul cutiei"></td>
<td width="50%"><img src="media/photos/top-view.jpg" alt="Vedere de sus"></td>
</tr>
<tr>
<td><b>Interiorul cutiei.</b> Eliberată de barieră, bila mare cade prin gaură pe cartonul-balanță. Cartonul se înclină și eliberează bila mică, ce coboară spre dominouri.</td>
<td><b>Vedere de sus.</b> Cutia și dominourile în stânga, electronica la mijloc, mașinuța și zidul în dreapta.</td>
</tr>
<tr>
<td><img src="media/photos/electronics.jpg" alt="Electronica"></td>
<td><img src="media/photos/after-run.jpg" alt="După rulare"></td>
</tr>
<tr>
<td><b>Electronica.</b> Arduino Uno, driverul L298N și breadboard-ul. Senzorul ultrasonic stă pe bolul alb.</td>
<td><b>După o rulare.</b> Dominourile au căzut, iar zidul este dărâmat.</td>
</tr>
</table>

---

## Structura proiectului

```
chain_reaction/
  chain_reaction.ino   programul Arduino
media/
  photos/              fotografiile din README
  videos/              clipurile cu rularea completă
README.md
```

## Echipa

**M&Ms**

- **Miruna Maria Sommer** · [GitHub](https://github.com/Miruna-Sommer) · [LinkedIn](https://www.linkedin.com/in/miruna-sommer-007601444/)
- **Monica Manea**
- **Melisa Iliescu**

Mulțumim sponsorului **Hisense** pentru LED-ul folosit în secvența finală.
