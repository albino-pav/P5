PAV - P5: síntesis musical polifónica
=====================================

Obtenga su copia del repositorio de la práctica accediendo a [Práctica 5](https://github.com/albino-pav/P5) 
y pulsando sobre el botón `Fork` situado en la esquina superior derecha. A continuación, siga las
instrucciones de la [Práctica 2](https://github.com/albino-pav/P2) para crear una rama con el apellido de
los integrantes del grupo de prácticas, dar de alta al resto de integrantes como colaboradores del proyecto
y crear la copias locales del repositorio.

Como entrega deberá realizar un *pull request* con el contenido de su copia del repositorio. Recuerde que
los ficheros entregados deberán estar en condiciones de ser ejecutados con sólo ejecutar:

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~.sh
  make release
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

> **Memòria de la pràctica — Abril Llamas Fenoll i Enxin Lina Wu**
>
> Tot el que es demana es pot regenerar des de zero amb:
>
> ~~~sh
> make release                          # compila i instal·la synth a ~/PAV/bin
> cd work
> python3 scripts/genera_muestras.py    # sons propis per a FicTabla i Sampler
> bash scripts/genera_audios.sh         # tots els .wav de la pràctica
> python3 scripts/graficas.py           # totes les gràfiques (directori img/)
> ~~~
>
> Instruments nous (a `src/instruments/`): `Seno`, `FicTabla`, `Sampler`, `SenoVibrato` i
> `InstrumentFM`. Efectes nous (a `src/effects/`): `Distorsion` i `Eco`. També s'ha refet el `Vibrato`
> perquè faci servir un búfer (línia de retard). Tots s'han afegit a
> `instrument.cpp`/`effect.cpp` i a `src/meson.build`.

#### Tasques prèvies (apartat 2.2 de l'enunciat)

- `make release` compila sense errors (cal tenir instal·lats `meson`, `ninja`, `libsndfile` i `doxygen`).
- `midi2sco --help` mostra l'ús: `midi2sco [options] <file-midi> <file-score>`, amb opcions `--bpm`
  (per defecte `auto`, pren el primer *tempo* del MIDI) i `--tpb` (120).
- Convertint `samples/Hawaii5-0.mid` s'obté un *score* amb 16 canals (un per pista). Els comentaris de la
  capçalera diuen què és cada pista: ROLL, KICK SN, HAT, TYMP, KICK 2, SNARE 2, TAMBORINE, BASS, GTR,
  BRASS, HARD BRASS, FLUTE 1/2, TROMBONES, MORE BONES i HARD BRASS 2, a un *tempo* de 163 bpm.
- **Com comença la cançó:** les primeres línies són totes del canal 1 (ROLL), nota 40, notes molt curtes
  (20-30 ticks) i molt seguides, i amb una *velocity* que va creixent (21, 6, 12, 18, 44, 31… fins a més de
  90). És el famós redoble de caixa en *crescendo* de l'inici de la sintonia.

#### Correccions al codi de partida

En fer les gràfiques vaig trobar dues coses que convé saber:

1. **Error a `envelope_adsr.cpp`:** quan acaba el bucle de l'atac, la variable `value` val `1+step`, i la
   caiguda començava des d'aquest valor i no des d'1. Amb atacs llargs no es nota, però amb un atac de
   4 mostres (`ADSR_A=0.0001`) la nota quedava un 33 % més forta. S'ha afegit `value = 1.0;` abans de la
   caiguda.
2. **El trémolo del repositori no és el de l'enunciat:** `tremolo.cpp` fa
   `x *= ((2 - A) + A·sin(fase)) / 2`, que oscil·la entre 1 i 1-A (no entre 1 i 1-2A). Les gràfiques
   d'aquesta memòria es basen en el codi real.
3. **El vibrato del repositori feia petits salts:** quan se li acabaven les mostres del búfer, extrapolava,
   i a l'espectrograma s'hi veia un clic. S'ha refet amb una línia de retard (vegeu l'apartat d'efectes).

A modo de memoria de la práctica, complete, en este mismo documento y usando el formato *markdown*, los
ejercicios indicados.

Ejercicios.
-----------

### Envolvente ADSR.

Tomando como modelo un instrumento sencillo (puede usar el InstrumentDumb), genere cuatro instrumentos que
permitan visualizar el funcionamiento de la curva ADSR.

* Un instrumento con una envolvente ADSR genérica, para el que se aprecie con claridad cada uno de sus
  parámetros: ataque (A), caída (D), mantenimiento (S) y liberación (R).
* Un instrumento *percusivo*, como una guitarra o un piano, en el que el sonido tenga un ataque rápido, no
  haya mantenimiemto y el sonido se apague lentamente.
  - Para un instrumento de este tipo, tenemos dos situaciones posibles:
    * El intérprete mantiene la nota *pulsada* hasta su completa extinción.
    * El intérprete da por finalizada la nota antes de su completa extinción, iniciándose una disminución
	  abrupta del sonido hasta su finalización.
  - Debera representar en esta memoria **ambos** posibles finales de la nota.
* Un instrumento *plano*, como los de cuerdas frotadas (violines y semejantes) o algunos de viento. En
  ellos, el ataque es relativamente rápido hasta alcanzar el nivel de mantenimiento (sin sobrecarga), y la
  liberación también es bastante rápida.

Para los cuatro casos, deberá incluir una gráfica en la que se visualice claramente la curva ADSR. Deberá
añadir la información necesaria para su correcta interpretación, aunque esa información puede reducirse a
colocar etiquetas y títulos adecuados en la propia gráfica (se valorará positivamente esta alternativa).

**Resposta.** Els quatre instruments són l'instrument `Seno` (nota La3, 220 Hz) amb paràmetres ADSR
diferents. Fitxers a `work/adsr/` (els `.orc`, els `.sco` i els `.wav`). Ordres:

~~~sh
cd work/adsr
synth generica.orc  nota.sco       generica.wav              # nota de 1.5 s
synth percusiva.orc nota_larga.sco percusiva_mantenida.wav   # NoteOff als 2.5 s
synth percusiva.orc nota_corta.sco percusiva_soltada.wav     # NoteOff als 0.5 s
synth plana.orc     nota.sco       plana.wav
~~~

| Instrument | ADSR_A | ADSR_D | ADSR_S | ADSR_R |
|---|---|---|---|---|
| Genèric   | 0.15 s | 0.25 s | 0.5 | 0.4 s |
| Percussiu | 5 ms   | 1.5 s  | 0   | 0.05 s |
| Pla       | 60 ms  | 10 ms  | 1   | 80 ms |

A les gràfiques, en gris hi ha la senyal i en blau l'envolvent mesurada (mòdul de la senyal analítica,
suavitzat), normalitzada perquè el màxim valgui 1.

**Genèric.** S'hi veuen les quatre fases: puja fins a 1 en 0.15 s, baixa fins a 0.5 en 0.25 s, es manté
fins al NoteOff i s'apaga en 0.4 s.

![ADSR genèrica](img/adsr_generica.png)

**Percussiu.** Atac gairebé instantani i S = 0, de manera que la fase de caiguda fa d'extinció lenta.
A dalt, l'intèrpret manté la tecla: la nota s'apaga sola a 1.5 s i el NoteOff de 2.5 s ja no fa res.
A baix, l'intèrpret deixa anar la tecla a 0.5 s: comença la liberació (R = 50 ms) i el so s'apaga de cop.

![ADSR percussiva](img/adsr_percusiva.png)

**Pla.** Atac ràpid fins al nivell de manteniment S = 1 (sense sobrecàrrega: el pic i el manteniment
coincideixen) i liberació també ràpida, com un violí o una flauta.

![ADSR plana](img/adsr_plana.png)

### Instrumentos Dumb y Seno.

Implemente el instrumento `Seno` tomando como modelo el `InstrumentDumb`. La señal **deberá** formarse
mediante búsqueda de los valores en una tabla.

- Incluya, a continuación, el código del fichero `seno.cpp` con los métodos de la clase Seno.
- Explique qué método se ha seguido para asignar un valor a la señal a partir de los contenidos en la tabla,
  e incluya una gráfica en la que se vean claramente (use pelotitas en lugar de líneas) los valores de la
  tabla y los de la señal generada.
- Si ha implementado la síntesis por tabla almacenada en fichero externo, incluya a continuación el código
  del método `command()`.

**Resposta.**

Codi de `src/instruments/seno.cpp`:

~~~cpp
#include <iostream>
#include <math.h>
#include "seno.h"
#include "keyvalue.h"

#include <stdlib.h>

using namespace upc;
using namespace std;

Seno::Seno(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  int N;
  if (!kv.to_int("N", N))
    N = 40; //default value

  // Tabla con un periodo de sinusoide
  tbl.resize(N);
  float phase = 0, step_tbl = 2 * M_PI / (float) N;
  for (int i = 0; i < N; ++i) {
    tbl[i] = sin(phase);
    phase += step_tbl;
  }
  index = 0;
  step = 0;
  A = 0;
}

void Seno::command(long cmd, long note, long vel) {
  if (cmd == 9) {        //'Key' pressed: attack begins
    bActive = true;
    adsr.start();
    index = 0;
    A = vel / 127.;
    // Note = 69 + 12 log2(f0/440)  ->  f0 = 440 * 2^((Note-69)/12)
    float f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    // Recorremos la tabla (N muestras = 1 periodo) a razón de N*f0/fs muestras por muestra
    step = tbl.size() * f0 / SamplingRate;
  }
  else if (cmd == 8) {   //'Key' released: sustain ends, release begins
    adsr.stop();
  }
  else if (cmd == 0) {   //Sound extinguished without waiting for release to end
    adsr.end();
  }
}

const vector<float> & Seno::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive)
    return x;

  const unsigned int N = tbl.size();
  for (unsigned int i = 0; i < x.size(); ++i) {
    // Interpolación lineal entre la muestra anterior y la posterior
    unsigned int i0 = (unsigned int) index;     // floor(index)
    unsigned int i1 = (i0 + 1) % N;             // el siguiente del último es el primero
    float frac = index - i0;
    x[i] = A * ((1 - frac) * tbl[i0] + frac * tbl[i1]);

    index += step;
    while (index >= N) index -= N;              // continuidad de fase
  }
  adsr(x); //apply envelope to x and update internal status of ADSR

  return x;
}
~~~

**Mètode.** La taula guarda un període de sinusoide en N mostres. Si la recorrem de 1 en 1 (com fa
`InstrumentDumb`) sempre surt la mateixa freqüència, fs/N = 44100/40 = 1102.5 Hz. Per obtenir una nota
de freqüència f0 = 440·2^((Note-69)/12) cal avançar `step = N·f0/fs` posicions de taula per cada mostra
de sortida. Aquest pas no és enter, i per això:

- l'índex `index` és un `float` que no es reinicia entre crides a `synthesize()` (continuïtat de fase) i
  que es fa tornar a l'interval [0, N) restant N;
- el valor de cada mostra s'obté per **interpolació lineal** entre `tbl[floor(index)]` i la mostra següent,
  tenint en compte que la següent de l'última és la primera (`(i0+1) % N`).

A la gràfica, amb una taula petita (N = 16) i una nota La5 (880 Hz, pas 0.319), es mostra **un sol
període**, començant al màxim de la taula (k = 4). Els cercles taronja són els valors de la taula, situats
on cauen en el temps, i els punts blaus són les mostres generades. Com que
el pas és més petit que 1, entre cada dos valors de la taula surten unes 3 mostres interpolades, i totes
cauen sobre el sinus ideal.

![Taula i senyal generada](img/seno_tabla.png)

Comparació de l'escala `doremi.sco` amb els dos instruments (`work/seno/`): l'`InstrumentDumb` sona sempre
a 1102.5 Hz i el `Seno` fa correctament Do4-Re4-…-Do5.

![Dumb vs Seno](img/dumb_vs_seno.png)

~~~sh
cd work/seno
synth dumb.orc ../doremi.sco doremi_dumb.wav
synth seno.orc ../doremi.sco doremi_seno.wav
synth fictabla.orc ../doremi.sco doremi_fictabla.wav    # taula llegida d'un fitxer
~~~

**Síntesi per taula de fitxer extern (`FicTabla`)** i **sampler (`Sampler`).** `FicTabla` és com `Seno`
però el constructor llegeix la taula d'un fitxer WAVE (paràmetre `file=`) que conté un sol període.
Mètode `command()`:

~~~cpp
void FicTabla::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    index = 0;
    A = vel / 127.;
    double f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    step = tbl.size() * f0 / SamplingRate;   // la tabla contiene un único periodo
  }
  else if (cmd == 8) {
    adsr.stop();
  }
  else if (cmd == 0) {
    adsr.end();
  }
}
~~~

El `Sampler` reprodueix la gravació sencera una sola vegada, sense dependre del pitch ni del NoteOff (per a
percussions). El seu `command()`:

~~~cpp
void Sampler::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    index = 0;          // incremento de fase = 1: la tabla se recorre muestra a muestra
    A = vel / 127.;
  }
  // NoteOff (8) y EndNote (0) no tienen efecto: la nota acaba con la tabla.
}
~~~

i a `synthesize()`, quan s'arriba al final de la taula, s'omple el bloc amb zeros i es crida `adsr.end()`.

Els sons no s'han baixat d'internet: es generen amb `work/scripts/genera_muestras.py` (taules d'un cicle
de trompeta, orgue, baix i dent de serra per síntesi additiva, i bombo, caixa, charles, tom, maraca i
plateret a partir de sinus amb escombrat de freqüència i soroll filtrat). Són a `work/music/samples/`.

### Efectos sonoros.

- Incluya dos gráficas en las que se vean, claramente, el efecto del trémolo y el vibrato sobre una señal
  sinusoidal. Deberá explicar detalladamente cómo se manifiestan los parámetros del efecto (frecuencia e
  índice de modulación) en la señal generada (se valorará que la explicación esté contenida en las propias
  gráficas, sin necesidad de mucha *literatura*).
- Si ha generado algún efecto por su cuenta, explique en qué consiste, cómo lo ha implementado y qué
  resultado ha producido. Incluya, en el directorio `work/ejemplos`, los ficheros necesarios para apreciar
  el efecto, e indique, a continuación, la orden necesaria para generar los ficheros de audio usando el
  programa `synth`.

**Resposta.** Fitxers a `work/efectos/`. En tots dos casos s'aplica l'efecte a un sinus de 440 Hz d'1 s
d'un instrument `Seno` amb envolvent plana (`seno_plano.orc`), per veure només l'efecte.

~~~sh
cd work/efectos
synth -e efectos.orc seno_plano.orc tremolo.sco tremolo.wav
synth -e efectos.orc seno_plano.orc vibrato.sco vibrato.wav
synth -e efectos.orc seno_plano.orc vibrato_grafica.sco vibrato_grafica.wav
synth -e efectos.orc seno.orc doremi_efectos.sco doremi_efectos.wav   # escala amb trémolo i vibrato
synth -e efectos.orc seno.orc doremi_fm.sco doremi_fm.wav             # vibrato fm=2000 Hz, I=24
~~~

**Trémolo** (A = 0.25, fm = 4 Hz). La freqüència de modulació és el nombre d'oscil·lacions del volum per
segon: el període de l'envolvent és 1/fm = 0.25 s. La profunditat A és l'excursió de l'amplitud: amb el codi
del repositori l'envolvent va d'1 a 1-A = 0.75.

![Trémolo](img/tremolo.png)

**Vibrato.** L'àudio d'exemple (`vibrato.wav`) és un La5 amb I = 1 semitò i fm = 2 Hz. Per a la gràfica
(`vibrato_grafica.wav`), en canvi, s'ha fet servir una nota greu (La2, 110 Hz) i un vibrato exagerat
(I = 4 semitons, fm = 2 Hz), perquè en una gràfica temps-amplitud es puguin veure les oscil·lacions una a una.
A dalt hi ha un període sencer del vibrato (1/fm = 0.5 s), amb la freqüència instantània teòrica en vermell:
quan la freqüència puja, les oscil·lacions s'apropen, i quan baixa, s'allunyen. A baix, les dues ampliacions
mostren el període del senyal T = 1/f al màxim (132.7 Hz, T = 7.5 ms) i al mínim (87.3 Hz, T = 11.5 ms).
I és la **baixada màxima** en semitons: el mínim és f0·2^(-4/12) = 87.3 Hz i, com que la moduladora és
simètrica en escala lineal, la pujada màxima és la mateixa en Hz (132.7 Hz).

![Vibrato](img/vibrato.png)

**Per què cal un búfer.** El vibrato canvia el pitch llegint la senyal d'entrada més de pressa o més a poc a
poc del que arriba: quan el pitch baixa, la sortida va més lenta que l'entrada, i les mostres que encara no
s'han llegit s'han de guardar en algun lloc. Per això `vibrato.cpp` fa servir una **línia de retard**
circular: y[n] = x[n - d(n)], amb d(n) = I/ω·(1 - cos(ω n)) ≥ 0 i ω = 2π fm/fs. El ritme de lectura és
1 - d'(n) = 1 - I·sin(ω n), que és el vibrato que volem, i com que el retard mai és negatiu el sistema és
causal (no necessita mostres futures). El retard màxim és 2I/ω mostres (394 per al La5 amb I = 1 semitò), que és la
mida del búfer. Les mostres que no cauen sobre una posició entera s'interpolen linealment:

~~~cpp
void Vibrato::operator()(std::vector<float> &x) {
  const unsigned int L = buffer.size();
  for (unsigned int i = 0; i < x.size(); i++) {
    buffer[pos] = x[i];
    float d = I / inc_fase_mod * (1 - cos(fase_mod));
    // leemos d muestras atrás, con interpolación lineal entre las dos más cercanas
    float r = pos + L - d;
    unsigned int k = (unsigned int) r;
    float frac = r - k;
    x[i] = (1 - frac) * buffer[k % L] + frac * buffer[(k + 1) % L];
    if (++pos == L) pos = 0;
    fase_mod += inc_fase_mod;
    if (fase_mod > 2 * M_PI) fase_mod -= 2 * M_PI;
  }
}
~~~

Amb valors "d'una altra criatura" (fm = 2000 Hz, I = 24, `doremi_fm.wav`) ja no se sent cap vibrato:
apareixen bandes laterals a f0 ± k·2000 Hz i el timbre canvia completament. És la síntesi FM (PM).

A l'escala `doremi_efectos.sco` el trémolo s'aplica a Re-Mi-Fa i el vibrato a Sol-La-Si. Les ordres
d'encendre i apagar els efectes s'han posat als silencis entre notes (en encendre'l, el búfer es buida i el
retard torna a 0).

**Efecte propi: distorsió (`Distorsion`).** Simula un pedal d'*overdrive*: saturació suau amb tangent
hiperbòlica, normalitzada perquè un senyal d'amplitud 1 continuï valent 1, i un recort dur opcional:

~~~cpp
void Distorsion::operator()(std::vector<float> &x) {
  float norm = tanh(G);
  for (unsigned int i = 0; i < x.size(); i++) {
    float y = tanh(G * x[i]) / norm;
    if (y > clip) y = clip;
    else if (y < -clip) y = -clip;
    x[i] = y;
  }
}
~~~

Paràmetres: `G` (guany abans de saturar; com més gran, més distorsió) i `clip` (nivell de recort, 1 = cap).
Una entrada sinusoidal es converteix en gairebé quadrada i, com que la corba és simètrica, apareixen
harmònics **senars** (3f0, 5f0, 7f0…). Aplicada a la guitarra (taula de dent de serra) dona un so de
guitarra elèctrica saturada.

![Distorsió](img/distorsion.png)

Fitxers a `work/ejemplos/`:

~~~sh
cd work/ejemplos
synth -e distorsion.orc seno.orc nota_distorsion.sco nota_distorsion.wav
synth guitarra.orc ../doremi.sco doremi_sin_distorsion.wav
synth -e distorsion.orc guitarra.orc doremi_distorsion.sco doremi_distorsion.wav
~~~

### Síntesis FM.

Construya un instrumento de síntesis FM, según las explicaciones contenidas en el enunciado y el artículo
de [John M. Chowning](https://web.eecs.umich.edu/~fessler/course/100/misc/chowning-73-tso.pdf). El
instrumento usará como parámetros **básicos** los números `N1` y `N2`, y el índice de modulación `I`, que
deberá venir expresado en semitonos.

- Use el instrumento para generar un vibrato de *parámetros razonables* e incluya una gráfica en la que se
  vea, claramente, la correspondencia entre los valores `N1`, `N2` e `I` con la señal obtenida.
- Use el instrumento para generar un sonido tipo clarinete y otro tipo campana. Tome los parámetros del
  sonido (N1, N2 e I) y de la envolvente ADSR del citado artículo. Con estos sonidos, genere sendas escalas
  diatónicas (fichero `doremi.sco`) y ponga el resultado en los ficheros `work/doremi/clarinete.wav` y
  `work/doremi/campana.work`.
  * También puede colgar en el directorio work/doremi otras escalas usando sonidos *interesantes*. Por
    ejemplo, violines, pianos, percusiones, espadas láser de la
    [Guerra de las Galaxias](https://www.starwars.com/), etc.

**Resposta.**

**Instrument amb vibrato (`SenoVibrato`).** Abans de l'FM, i tal com demana l'enunciat (apartat 5), s'ha fet
un instrument per taula que porta el vibrato com a paràmetre de l'`.orc` (`fm` en Hz, `I` en semitons).
L'índex de la taula avança `step0·2^(I/12·sin(2π fm n/fs))`, de manera que el pitch oscil·la ±I semitons.
Es fa servir com a flauta (`work/doremi/flauta.wav`).

**Instrument FM (`InstrumentFM`).** Implementa x[n] = A·e[n]·sin(2π fc n/fs + I·sin(2π fm n/fs)), on
e[n] és l'envolvent ADSR. **Relació amb la freqüència fonamental** (pregunta de l'annex):
si fc/fm = N1/N2, la senyal és periòdica amb fo = fc/N1 = fm/N2, és a dir, per a una nota de pitch f0:

> fc = N1·f0, fm = N2·f0

Paràmetres de l'`.orc`:

| Paràmetre | Significat |
|---|---|
| `N1`, `N2` | relació de la portadora i la moduladora amb la fonamental (reals: es poden fer relacions no racionals) |
| `I` | índex de modulació constant |
| `I1`, `I2` | índex dinàmic: I(n) = I1 + (I2-I1)·e[n], segueix l'envolvent com proposa Chowning (fig. 10) |
| `ISEMI` | índex expressat en **semitons** (extensió del vibrato ν): I = fc/fm·(2^(ν/12)-1)/(2^(ν/12)+1) |

L'enunciat del README demana I en semitons. Amb `ISEMI` es pot donar així, però per a timbres no serveix:
amb aquesta conversió l'índex sempre és més petit que fc/fm, i per a la campana de Chowning (fc/fm = 1/1.4,
I = 10) seria impossible. Per això també s'accepta l'índex directe (`I`, `I1`, `I2`).

~~~cpp
void InstrumentFM::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    fase_c = fase_m = 0;
    A = vel / 127.;
    double f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    double fc = N1 * f0, fm = N2 * f0;  // fo = fc/N1 = fm/N2
    inc_c = 2 * M_PI * fc / SamplingRate;
    inc_m = 2 * M_PI * fm / SamplingRate;
    if (semitones) {
      // Extensión de vibrato nu (semitonos) -> índice: I = fc/fm (2^(nu/12)-1)/(2^(nu/12)+1)
      double r = pow(2.0, Isemi / 12.0);
      I1 = I2 = (fc / fm) * (r - 1) / (r + 1);
    }
  }
  else if (cmd == 8) adsr.stop();
  else if (cmd == 0) adsr.end();
}
~~~

**Vibrato amb l'instrument FM.** Per fer un vibrato de fm = 2 Hz amb una nota de f0 = 110 Hz cal
N2 = 2/110 = 0.0181818. Amb N1 = 1 (fc = 110 Hz) i ISEMI = 8 semitons, l'índex queda I = 12.49. La freqüència
instantània és fc + I·fm·cos(2π fm t): oscil·la entre 85.0 i 135.0 Hz (8 semitons de l'una a l'altra), amb
període 1/fm = 0.5 s. Igual que abans, a la gràfica temps-amplitud es veu com les oscil·lacions s'apropen
quan la freqüència és alta i s'allunyen quan és baixa (fitxers `work/fm/vibrato_fm_grafica.*`; el
`vibrato_fm.wav` és un vibrato més suau, d'1 semitò, sobre un La5).

![Vibrato FM](img/fm_vibrato.png)

~~~sh
cd work/fm
synth vibrato_fm.orc nota.sco vibrato_fm.wav
synth vibrato_fm_grafica.orc nota_grafica.sco vibrato_fm_grafica.wav
~~~

**Clarinet i campana** (paràmetres del treball de Chowning):

| So | N1 | N2 | I | ADSR |
|---|---|---|---|---|
| Clarinet | 3 | 2 | de 2 a 4 (`I1=2; I2=4`) | A=80 ms, D=60 ms, S=0.85, R=0.1 s |
| Campana  | 1 | 1.4 | de 0 a 10 (`I1=0; I2=10`), segueix l'envolvent | A=2 ms, D=4 s, S=0, R=3 s |

- **Clarinet:** fc = 3f0 i fm = 2f0, així que les components fc ± k·fm = (3 ± 2k)·f0 són només els
  harmònics **senars**, com en un tub tancat.
- **Campana:** fc/fm = 1/1.4 no és racional amb nombres petits; les parcials a f0·|1 ± 1.4k| són
  **inharmòniques**. L'índex segueix l'envolvent: al principi el so és molt brillant (I = 10) i es va
  tornant gairebé un sinus mentre s'apaga, com una campana de debò.

![Espectres FM](img/fm_espectros.png)

Escales a `work/doremi/` (també hi ha `clarinete.orc`, `campana.orc`, etc.):

~~~sh
cd work/doremi
synth clarinete.orc doremi.sco clarinete.wav
synth -g 0.25 campana.orc doremi_largo.sco campana.wav    # silenci final perquè ressoni la cua
~~~

La campana i el gong fan servir `doremi_largo.sco`, que només canvia l'última espera (720 ticks), perquè el
`synth` s'atura a l'última ordre i tallaria la cua. També tenen menys guany (`-g 0.25`), perquè les cues de
diverses notes se sumen i saturaven.

Altres sons *interessants* a `work/doremi/`: `metal.wav` (brass de Chowning, N1=N2=1, I de 0 a 5),
`piano_fm.wav` (piano elèctric, índex que decau), `gong.wav` (N2 = √2), `flauta.wav` (`SenoVibrato`),
`organo.wav` (`FicTabla`) i `espada_laser.wav` (FM greu amb N2 = 1.005, que fa un batec lent).

### Orquestación usando el programa synth.

Use el programa `synth` para generar canciones a partir de su partitura MIDI. Como mínimo, deberá incluir la
*orquestación* de la canción *You've got a friend in me* (fichero `ToyStory_A_Friend_in_me.sco`) del genial
[Randy Newman](https://open.spotify.com/artist/3HQyFCFFfJO3KKBlUfZsyW/about).

- En este triste arreglo, la pista 1 corresponde al instrumento solista (puede ser un piano, flauta,
  violín, etc.), y la 2 al bajo (bajo eléctrico, contrabajo, tuba, etc.).
- Coloque el resultado, junto con los ficheros necesarios para generarlo, en el directorio `work/music`.
- Indique, a continuación, la orden necesaria para generar la señal (suponiendo que todos los archivos
  necesarios están en el directorio indicado).

**Resposta.** El MIDI original és a 116 bpm i el *score* està a 120 ticks per pulsació:

- Pista 1 (solista): **piano elèctric FM** (`InstrumentFM`, N1 = N2 = 1, índex de 2.5 a 0.3 seguint una
  envolvent percussiva), amb un trémolo suau (A = 0.12, fm = 5 Hz) a l'estil Rhodes.
- Pista 2 (baix i acompanyament): **`FicTabla`** amb un cicle de baix (`samples/ciclo_bajo.wav`).

~~~sh
cd work/music
synth -b 116 -g 0.25 -e toystory_efectos.orc toystory.orc toystory.sco toystory.wav
~~~

`toystory.sco` és el `ToyStory_A_Friend_in_me.sco` original amb una línia afegida al principi per activar
el trémolo al canal 1. El guany `-g 0.25` deixa el pic a -2.7 dBFS, sense saturació.

También puede orquestar otros temas más complejos, como la banda sonora de *Hawaii5-0* o el villacinco de
John Lennon *Happy Xmas (War Is Over)* (fichero `The_Christmas_Song_Lennon.sco`), o cualquier otra canción
de su agrado o composición. Se valorará la riqueza instrumental, su modelado y el resultado final.
- Coloque los ficheros generados, junto a sus ficheros `score`, `instruments` y `efffects`, en el directorio
  `work/music`.
- Indique, a continuación, la orden necesaria para generar cada una de las señales usando los distintos
  ficheros.

**Resposta: Hawaii 5-0** (`work/music/hawaii.*`, 163 bpm). Cada canal és una pista del MIDI:

| Canal | Pista | Instrument |
|---|---|---|
| 1, 6 | ROLL, SNARE 2 | `Sampler` caixa |
| 2, 5 | KICK SN, KICK 2 | `Sampler` bombo |
| 3 | HAT | `Sampler` charles |
| 7 | TAMBORINE | `Sampler` maraca |
| 4 | TYMP | `InstrumentFM` timbal (N1=1, N2=1.5, decaïment ràpid) |
| 8 | BASS | `FicTabla` baix |
| 9 | GTR | `FicTabla` dent de serra + efecte **Distorsion** |
| 10, 11 | BRASS, HARD BRASS | `InstrumentFM` brass de Chowning (+ **Vibrato** al 10) |
| 16 | HARD BRASS 2 | `FicTabla` trompeta |
| 12, 13 | FLUTE 1, 2 | `SenoVibrato` (vibrato lleugerament diferent a cada flauta) |
| 14, 15 | TROMBONES | `InstrumentFM` brass més fosc (I de 0 a 2.5) |

~~~sh
cd work/music
synth -b 163 -g 0.14 -e hawaii_efectos.orc hawaii.orc hawaii.sco hawaii.wav
~~~

`hawaii.sco` és l'original amb dues línies inicials que activen la distorsió (canal 9) i el vibrato
(canal 10). La durada obtinguda (108.5 s) coincideix amb la del `samples/Hawaii5-0.wav` de referència.

**Resposta: Political Science (Randy Newman)** (`work/music/political_science.*`, 132 bpm). Un fragment
curt (un compàs d'introducció i 16 compassos) amb l'estil de piano de vodevil de la cançó: baix *oom-pah*
(fonamental i quinta) i acords curts a contratemps. La partitura no ve de cap MIDI: l'escriu
`work/scripts/political_science.py`, i és una transcripció aproximada feta a mà.

| Canal | Paper | Instrument | Efecte |
|---|---|---|---|
| 1 | melodia | `InstrumentFM` piano (N1 = N2 = 1, índex de 2.5 a 0.3) | **Eco** (nou) |
| 2 | baix *oom* | `FicTabla` baix | — |
| 3 | acords *pah* | `FicTabla` piano (`ciclo_piano.wav`) | Trémolo |
| 4, 5, 6 | bombo, charles, plateret | `Sampler` | — |

**Efecte nou: eco (`Eco`).** Repeteix el so cada `delay` segons, cada vegada `g` vegades més fluix:
y[n] = x[n] + g·y[n-D], amb D = delay·fs. També fa servir una línia de retard circular (de D mostres) on
es guarda la sortida passada. `mix` barreja el so original i l'eco. A la cançó, `delay = 0.227 s` és mitja
negra a 132 bpm, de manera que els ecos cauen a temps amb la música. Amb g < 1 l'eco sempre s'apaga
(per seguretat, si g ≥ 1 es limita a 0.9).

~~~cpp
void Eco::operator()(std::vector<float> &x) {
  for (unsigned int i = 0; i < x.size(); i++) {
    float y = x[i] + g * buffer[pos];
    buffer[pos] = y;
    if (++pos == buffer.size()) pos = 0;
    x[i] += mix * (y - x[i]);
  }
}
~~~

~~~sh
cd work
python3 scripts/political_science.py      # escriu music/political_science.sco
cd music
synth -b 132 -g 0.25 -e political_science_efectos.orc political_science.orc political_science.sco political_science.wav
~~~

Totes les senyals s'han revisat (pic, nombre de mostres saturades i transitoris d'alta freqüència):
cap fitxer satura i les cançons tenen el pic a uns -3 dBFS.

> NOTA:
>
> No olvide escuchar el resultado generado y comprobar que no se producen ruidos extraños o distorsiones.
> Sobre todo, tenga en cuenta la salud auditiva de quien será encargado de corregir su trabajo.
