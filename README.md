# Mașinărie cu reacție în lanț – Perpetuum Hackathon 2026

Am construit această mașinărie Rube Goldberg, controlată de Arduino, de la zero și în doar **8 ore**, la **Perpetuum 2026**, competiția de inginerie de la Politehnica București. Cu ea am obținut **locul 6 din 20 de echipe**.

Mașinăria pornește când cineva apropie mâna de un senzor ultrasonic. Un servomotor ridică o barieră și eliberează o bilă mare, care intră în cutie și coboară pe rampe de carton. Pe drum, ea apasă pe un carton care se balansează și ridică opritorul unei bile mici. Bila mică se eliberează, coboară pe pantă, iese din cutie și împinge un șir de dominouri.
Ultimul domino acoperă un fotorezistor, iar Arduino-ul pornește o mașinuță cu motor DC care dărâmă un zid din lemn. La final, un LED clipește și un buzzer redă un sunet de explozie.

Am realizat construcția mecanică, montajul electronic și programul în C++, în echipa **M&Ms**: Miruna Sommer, Monica Manea și Melisa Iliescu.

<p align="center">
  <img src="media/photos/machine.jpg" alt="Mașinăria terminată" width="520">
</p>

## Demo

**Din față:** apropii mâna de senzor și pornește totul.

https://github.com/user-attachments/assets/01b3f61f-cf66-4047-982a-133af6895fe5

**Din lateral:** se vede cum bila mare coboară prin cutie, ridică prin balansare cartonul și eliberează bila mică, care pornește spre dominouri.

https://github.com/user-attachments/assets/08b06c8f-bc28-442b-8333-a4518791761a

## Cum funcționează

```mermaid
flowchart LR
    A["Mâna lângă<br/>senzorul ultrasonic"] --> B["Servomotorul<br/>ridică bariera"]
    B --> C["Bila mare coboară prin cutie<br/>și ridică opritorul bilei mici"]
    C --> C2["Bila mică împinge<br/>dominourile"]
    C2 --> D["Ultimul domino cade<br/>pe fotorezistor"]
    D --> E["Mașinuța pornește<br/>și dărâmă zidul"]
    E --> F["LED-ul clipește<br/>+ sunet de explozie"]
```

1. **Pornirea.** Senzorul ultrasonic HC-SR04 stă pe un bol întors, la înălțimea mâinii. Când mâna ajunge la mai puțin de 10 cm, servomotorul ridică bariera de sus timp de 1,5 secunde și bila mare pleacă.
2. **Cele două bile și dominourile.** Bila mare intră în cutie și coboară pe niște rampe de carton. Pe drum, bila mare apasă pe un carton care funcționează ca o balanță: când un capăt coboară, celălalt se ridică și eliberează o bilă mică ținută pe o pantă. Bila mică iese din cutie pe rampa din față și împinge șirul de dominouri. Ultimul domino cade peste fotorezistor și îl acoperă.
3. **Mașinuța.** Arduino-ul vede că s-a întunecat și pornește motorul DC prin driverul L298N. Mașinuța merge înainte 600 ms și dărâmă zidul din bucăți de lemn.
4. **Finalul.** LED-ul primit de la sponsorul Hisense clipește de 4 ori, buzzer-ul face un sunet de „explozie” care coboară din ascuțit în grav, iar la sfârșit LED-ul rămâne aprins.

## Componente

| Componentă | La ce folosește |
|---|---|
| Arduino Uno | controlează toate etapele |
| Senzor ultrasonic HC-SR04 | detectează mâna care pornește mașinăria |
| Servomotor | ridică bariera care ține bila mare |
| Fotorezistor + rezistență (divizor de tensiune) | simte când cade ultimul domino |
| Motor DC + driver L298N | mișcă mașinuța |
| LED Hisense, pe al doilea canal al L298N | efectul de lumină de la final |
| Buzzer | sunetul de explozie |

Conexiunile la Arduino:

| Pin | Conectat la |
|---|---|
| D2 / D3 | HC-SR04 `TRIG` / `ECHO` |
| D5 | semnalul servomotorului |
| A0 | fotorezistorul |
| D9 / D4 | L298N `IN1` / `IN2` (sensul motorului) |
| D11 (PWM) | L298N `ENA` (viteza motorului) |
| D6 | L298N `IN3` (LED-ul) |
| A3 | buzzer |

## Codul

Tot programul e în [`chain_reaction/chain_reaction.ino`](chain_reaction/chain_reaction.ino).
Rulează o singură dată, etapă cu etapă, iar pentru încă o rulare se apasă RESET.
Programul nu trece la etapa următoare până nu se întâmplă evenimentul așteptat (mâna, apoi dominoul căzut), așa că nu se poate sări peste niciun pas.

### Senzorul de lumină se calibrează singur

Un prag fix pentru fotorezistor ar fi depins de cât de luminoasă e camera.
De aceea, la pornire, Arduino-ul face media a 10 citiri și ține minte cât de luminos e „normal”.
Dominoul e considerat căzut când lumina scade sub **jumătate** din valoarea asta:

```cpp
int prag = (long)luminaNormala * PROCENT_INTUNERIC / 100;
```

### Fără declanșări false

O umbră sau o mână care trece pe deasupra ar putea porni mașinuța prea devreme.
De aceea senzorul trebuie să fie acoperit **cel puțin 300 ms la rând**. Dacă se luminează între timp, cronometrul o ia de la zero:

```cpp
if (citesteLumina() < prag) {
  if (acoperitDeLa == 0) acoperitDeLa = millis();
  if (millis() - acoperitDeLa >= 300) break;   // dominoul chiar a căzut
} else {
  acoperitDeLa = 0;                             // a fost doar o umbră
}
```

### Pornirea mașinuței

Un motor DC are nevoie de mai multă putere ca să pornească decât ca să meargă. Pe de altă parte, cu cât mergea mai repede, cu atât devia mai tare de la direcție (vezi „Ce a fost greu”).
Așa că motorul primește întâi un impuls scurt (PWM 150 timp de 30 ms), apoi viteza scade la PWM 75.

### Sunetul de explozie

Nu am folosit nicio bibliotecă pentru sunet. Pinul buzzer-ului e pornit și oprit manual, iar frecvența scade de la 2000 Hz la 200 Hz.
Așa iese un sunet care coboară, ca o explozie, cam într-o secundă.

### Alte detalii

- `pulseIn` are un timeout de 30 ms, ca programul să nu rămână blocat dacă senzorul ultrasonic nu primește ecoul.
- Toate valorile pe care le-am ajustat în timpul testelor sunt sus în fișier, ca să le putem schimba repede:

```cpp
const int BARIERA_INCHIS  = 0;      // unghiul servomotorului cu bariera închisă
const int BARIERA_DESCHIS = 90;     // unghiul cu bariera deschisă
const int DISTANTA_MANA_CM = 10;    // de la ce distanță pornește
const int PROCENT_INTUNERIC = 50;   // sub ce procent din lumina normală a căzut dominoul
const int VITEZA = 75;              // viteza mașinuței (PWM 0–255)
const unsigned long DRUM_MS = 600;  // cât timp merge mașinuța
```

## Cum îl rulezi

1. Deschide `chain_reaction/chain_reaction.ino` în Arduino IDE (biblioteca `Servo` e deja inclusă).
2. Alege placa Arduino Uno și încarcă programul.
3. Deschide Serial Monitor la 9600 baud. Acolo se vede fiecare etapă pe rând.
4. Pregătește traseul: bila mare sus, în spatele barierei, bila mică pe panta ei din cutie, dominourile în șir, mașinuța la start și zidul refăcut. Fotorezistorul trebuie să rămână descoperit.
5. Apasă RESET și așteaptă 2 secunde, cât Arduino-ul măsoară lumina normală.
6. Apropie mâna de senzor.

Pentru încă o rulare, pune totul la loc și reia de la pasul 4.

## Ce a fost greu

- **Sincronizarea etapelor.** Partea mecanică nu face niciodată exact același lucru de două ori, așa că unghiul barierei, viteza și timpul mașinuței au trebuit ajustate până când fiecare pas a pornit sigur pe următorul.
- **Mașinuța.** Cel mai greu a fost să o facem să meargă cât de cât drept. Nu prea puteam controla direcția în care pleca, așa că a durat mult până am ajuns să lovească zidul de fiecare dată. Direcția i-o dădea bățul roșu prins de ea, pe care l-am tot ajustat, dar era foarte sensibil: o mică îndoire o trimitea în altă parte. Până la urmă am mutat zidul mai aproape, iar în cod am lăsat-o să meargă încet (PWM 75) și doar 600 ms. Cu cât drumul e mai scurt și mai lent, cu atât deviază mai puțin până la zid.
- **Montajul.** Multe fire, un singur Arduino și puțin timp. Au fost probleme și la conexiuni, și în cod, pe care a trebuit să le găsim și să le reparăm din mers.

## Poze

<table>
<tr>
<td width="50%"><img src="media/photos/inside.jpg" alt="Interiorul cutiei"></td>
<td width="50%"><img src="media/photos/top-view.jpg" alt="Vedere de sus"></td>
</tr>
<tr>
<td>Interiorul cutiei: bila mare iese de după barieră și coboară pe rampele de carton. Pe drum, ridică prin balansare cartonul care ține bila mică.</td>
<td>Vedere de sus: cutia și dominourile în stânga, electronica la mijloc, mașinuța și zidul în dreapta.</td>
</tr>
<tr>
<td><img src="media/photos/electronics.jpg" alt="Electronica"></td>
<td><img src="media/photos/after-run.jpg" alt="După rulare"></td>
</tr>
<tr>
<td>Electronica: Arduino Uno, driverul L298N și breadboard-ul. Senzorul ultrasonic e pe bolul alb.</td>
<td>După o rulare: dominourile au căzut și zidul e dărâmat.</td>
</tr>
</table>

## Echipa

- **Miruna Maria Sommer** · [GitHub](https://github.com/Miruna-Sommer) · [LinkedIn](https://www.linkedin.com/in/miruna-sommer-007601444/)
- **Monica Manea**
- **Melisa Iliescu**

Mulțumim sponsorului **Hisense** pentru LED-ul de la final.
