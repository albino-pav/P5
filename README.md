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

>Para visualizar los cuatro comportamientos solicitados se ha definido el fichero `work/adsr/adsr.orc` usando `InstrumentDumb` con los siguientes parámetros:
>
>| Caso | Canal | `ADSR_A` (s) | `ADSR_D` (s) | `ADSR_S` | `ADSR_R` (s) | Comportamiento |
>| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
>| **Genérico** | 1 | 0.2 | 0.3 | 0.5 | 0.4 | Se distinguen las cuatro fases (NoteOff en $t = 1.0\text{ s}$). |
>| **Percusivo (extinción)** | 2 | 0.01 | 1.0 | 0.0 | 0.05 | Ataque rápido y caída lenta hasta 0 antes del NoteOff ($t = 1.5\text{ s}$). |
>| **Percusivo (cortado)** | 2 | 0.01 | 1.0 | 0.0 | 0.05 | NoteOff en $t = 0.4\text{ s}$ que interrumpe el decay y fuerza un release rápido. |
>| **Plano** | 3 | 0.1 | 0.0 | 1.0 | 0.1 | Ataque rápido hasta el nivel de mantenimiento sin sobrecarga y liberación rápida. |

![Envolventes ADSR](img/adsr_curvas.png)


### Instrumentos Dumb y Seno.

Implemente el instrumento `Seno` tomando como modelo el `InstrumentDumb`. La señal **deberá** formarse
mediante búsqueda de los valores en una tabla.

- Incluya, a continuación, el código del fichero `seno.cpp` con los métodos de la clase Seno.
- Explique qué método se ha seguido para asignar un valor a la señal a partir de los contenidos en la tabla,
  e incluya una gráfica en la que se vean claramente (use pelotitas en lugar de líneas) los valores de la
  tabla y los de la señal generada.
- Si ha implementado la síntesis por tabla almacenada en fichero externo, incluya a continuación el código
  del método `command()`.

>#### Código de `src/instruments/seno.cpp`

```cpp
#include <iostream>
#include <math.h>
#include "seno.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

/**
 * \DONE Constructor de Seno: lee el tamaño de la tabla N de los parámetros
 * y almacena un periodo completo de una sinusoide.
 */
Seno::Seno(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  int N;

  if (!kv.to_int("N", N))
    N = 40; // Valor por defecto si no se especifica N

  // Inicializamos la tabla con un periodo completo de sinusoide [0, 2*pi)
  tbl.resize(N);
  float phase = 0.0f;
  float phase_step = 2.0f * M_PI / static_cast<float>(N);
  index = 0.0f;
  step = 0.0f;
  for (int i = 0; i < N; ++i) {
    tbl[i] = sin(phase);
    phase += phase_step;
  }
}

/**
 * \DONE Gestión de comandos MIDI: en NoteOn (9) calcula la frecuencia fundamental f0
 * a partir de la nota MIDI y determina el paso (step) para recorrer la tabla.
 */
void Seno::command(long cmd, long note, long vel) {
  if (cmd == 9) {        // NoteOn: comienza el ataque
    bActive = true;
    adsr.start();
    index = 0.0f;
    A = vel / 127.0f;

    // Conversión de nota MIDI a frecuencia fundamental: f0 = 440 * 2^((note - 69) / 12)
    float f0 = 440.0f * powf(2.0f, (note - 69.0f) / 12.0f);
    // Incremento de índice por muestra para recorrer tbl.size() muestras en un periodo (SamplingRate / f0)
    step = tbl.size() * f0 / static_cast<float>(SamplingRate);
  }
  else if (cmd == 8) {   // NoteOff: finaliza sustain y comienza release
    adsr.stop();
  }
  else if (cmd == 0) {   // EndNote: apagado inmediato sin esperar al release
    adsr.end();
  }
}

/**
 * \DONE Síntesis por tabla con interpolación lineal circular y continuidad de fase.
 */
const vector<float> & Seno::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive) {
    return x;
  }

  unsigned int N = tbl.size();
  for (unsigned int i = 0; i < x.size(); ++i) {
    // Índices enteros anterior (i0) y posterior (i1, circular) al índice real
    unsigned int i0 = static_cast<unsigned int>(index);
    unsigned int i1 = (i0 + 1) % N;
    float frac = index - static_cast<float>(i0);

    // Interpolación lineal entre tbl[i0] y tbl[i1]
    x[i] = A * (tbl[i0] + frac * (tbl[i1] - tbl[i0]));

    // Avanzamos el índice manteniendo continuidad de fase y ajuste circular
    index += step;
    while (index >= N)
      index -= N;
  }

  adsr(x); // Aplicamos la envolvente ADSR al bloque sintetizado
  return x;
}
```

>#### Método de asignación de valores desde la tabla
>
>Para generar la frecuencia fundamental $f_0 = 440 \cdot 2^{(\text{note}-69)/12}$, el índice de lectura de la tabla avanza en cada muestra un incremento real $\text{step} = N \cdot f_0 / f_s$. Como en general el índice no es entero, se aplica **interpolación lineal circular** entre las dos muestras adyacentes de la tabla:
>
>$$x[n] = A \cdot \left(\text{tbl}[i_0] + (\text{index} - i_0) \cdot (\text{tbl}[i_1] - \text{tbl}[i_0])\right)$$
>
>donde $i_0 = \lfloor \text{index} \rfloor$ y $i_1 = (i_0 + 1) \bmod N$ (garantizando la transición correcta entre la última muestra y la primera). Además, el índice conserva su parte fraccionaria entre llamadas a `synthesize()`, manteniendo la continuidad de fase.
>
>![Tabla vs Señal generada en Seno](img/seno_tabla.png)



### Efectos sonoros.

- Incluya dos gráficas en las que se vean, claramente, el efecto del trémolo y el vibrato sobre una señal
  sinusoidal. Deberá explicar detalladamente cómo se manifiestan los parámetros del efecto (frecuencia e
  índice de modulación) en la señal generada (se valorará que la explicación esté contenida en las propias
  gráficas, sin necesidad de mucha *literatura*).
- Si ha generado algún efecto por su cuenta, explique en qué consiste, cómo lo ha implementado y qué
  resultado ha producido. Incluya, en el directorio `work/ejemplos`, los ficheros necesarios para apreciar
  el efecto, e indique, a continuación, la orden necesaria para generar los ficheros de audio usando el
  programa `synth`.

>#### Trémolo
>
>El trémolo modula periódicamente la amplitud de la señal sinusoidal con frecuencia $f_m$ (periodo $T_m = 1/f_m$) y profundidad $A$, haciendo oscilar la envolvente entre $1$ y $1 - A$.
>
>![Efecto Trémolo](img/efecto_tremolo.png)

>#### Vibrato
>
>El vibrato modula periódicamente la frecuencia instantánea de la señal alrededor de $f_0$ con periodo $T_m = 1/f_m$. El parámetro $I$ (en semitonos) fija la desviación máxima hacia abajo ($f_{\min} = f_0 \cdot 2^{-I/12}$) y simétricamente hacia arriba ($f_{\max} = f_0 \cdot (2 - 2^{-I/12})$), provocando la compresión y expansión periódica de los ciclos de la onda.
>
>![Efecto Vibrato](img/efecto_vibrato.png)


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

>#### Vibrato con síntesis FM
>
>Se ha implementado el instrumento `FM` (`src/instruments/fm.cpp`) con $f_c = N_1 f_0$, $f_m = N_2 f_0$ y conversión del índice $I$ (en semitonos) a radianes mediante $I_{\text{rad}} = \frac{N_1}{N_2}(2^{I/12} - 1)$. En la gráfica se observa cómo `N1 = 1` fija la portadora en $f_c = 220\text{ Hz}$, `N2 = 0.025` fija el periodo de modulación $T_m = 1/(N_2 f_0) = 0.182\text{ s}$ ($f_m = 5.5\text{ Hz}$) y `I = 2` semitonos determina la excursión de frecuencia $\pm f_d = \pm 26.9\text{ Hz}$.
>
>![Vibrato mediante Síntesis FM](img/fm_vibrato.png)

>#### Escalas de clarinete y campana (`work/doremi/`)
>
>Siguiendo el artículo de Chowning (1973), se han sintetizado las escalas diatónicas (`work/doremi.sco`) en `work/doremi/clarinete.wav` y `work/doremi/campana.wav`:
>
>| Instrumento | Fichero `.orc` | `N1` | `N2` | `I` (semitonos) | ADSR (`A / D / S / R`) |
>| :--- | :--- | :---: | :---: | :---: | :---: |
>| **Clarinete** | `work/doremi/clarinete.orc` | 3 | 2 | 16 | `0.05 / 0.1 / 0.8 / 0.1` |
>| **Campana** | `work/doremi/campana.orc` | 1 | 1.414 | 36 | `0.005 / 1.2 / 0.0 / 0.1` |


### Orquestación usando el programa synth.

Use el programa `synth` para generar canciones a partir de su partitura MIDI. Como mínimo, deberá incluir la
*orquestación* de la canción *You've got a friend in me* (fichero `ToyStory_A_Friend_in_me.sco`) del genial
[Randy Newman](https://open.spotify.com/artist/3HQyFCFFfJO3KKBlUfZsyW/about).

- En este triste arreglo, la pista 1 corresponde al instrumento solista (puede ser un piano, flauta,
  violín, etc.), y la 2 al bajo (bajo eléctrico, contrabajo, tuba, etc.).
- Coloque el resultado, junto con los ficheros necesarios para generarlo, en el directorio `work/music`.
- Indique, a continuación, la orden necesaria para generar la señal (suponiendo que todos los archivos
  necesarios están en el directorio indicado).

También puede orquestar otros temas más complejos, como la banda sonora de *Hawaii5-0* o el villacinco de
John Lennon *Happy Xmas (War Is Over)* (fichero `The_Christmas_Song_Lennon.sco`), o cualquier otra canción
de su agrado o composición. Se valorará la riqueza instrumental, su modelado y el resultado final.
- Coloque los ficheros generados, junto a sus ficheros `score`, `instruments` y `efffects`, en el directorio
  `work/music`.
- Indique, a continuación, la orden necesaria para generar cada una de las señales usando los distintos
  ficheros.

> NOTA:
>
> No olvide escuchar el resultado generado y comprobar que no se producen ruidos extraños o distorsiones.
> Sobre todo, tenga en cuenta la salud auditiva de quien será encargado de corregir su trabajo.

>#### Orquestación de *You've got a friend in me* (`work/music/`)
>
>Se ha orquestado la partitura `ToyStory_A_Friend_in_me.sco` definiendo el fichero `work/music/toystory.orc` con dos instrumentos de síntesis FM:
>
>| Pista | Rol | Instrumento | Parámetros |
>| :---: | :--- | :--- | :--- |
>| **1** | Solista | Piano eléctrico (FM) | `N1=1; N2=1; I=12; ADSR_A=0.01; ADSR_D=0.35; ADSR_S=0.25; ADSR_R=0.15;` |
>| **2** | Bajo | Bajo eléctrico cálido (FM) | `N1=1; N2=1; I=5; ADSR_A=0.015; ADSR_D=0.25; ADSR_S=0.40; ADSR_R=0.12;` |
>
>Suponiendo que nos encontramos dentro del directorio `work/music/`, la orden para generar el fichero de audio resultante (`ToyStory_A_Friend_in_me.wav`) evitando saturación en los acordes es:
>
```sh
synth -g 0.35 toystory.orc ToyStory_A_Friend_in_me.sco ToyStory_A_Friend_in_me.wav
```
>#### Orquestación de *Happy Xmas (War Is Over)* (`work/music/`)
>
>Como ampliación, se ha orquestado el tema `The_Christmas_Song_Lennon.sco` modelando sus 8 pistas melódicas (piano, bajo, Rhodes, cuerdas, saxo, guitarra, coro y campanas) y las pistas de percusión en `lennon.orc` (combinando síntesis `FM` y `Seno`), e incorporando los 5 efectos de trémolo y vibrato definidos en `lennon_effects.orc` que controla la propia partitura.
>
>Suponiendo que nos encontramos dentro del directorio `work/music/`, la orden para generar el fichero de audio resultante (`The_Christmas_Song_Lennon.wav`) ajustando el tempo y evitando saturación en los pasajes polifónicos es:
>
```sh
synth -b 180 -g 0.05 -e lennon_effects.orc lennon.orc The_Christmas_Song_Lennon.sco The_Christmas_Song_Lennon.wav
```

