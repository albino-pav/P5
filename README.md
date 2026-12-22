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

### Instrumentos Dumb y Seno.

Implemente el instrumento `Seno` tomando como modelo el `InstrumentDumb`. La señal **deberá** formarse
mediante búsqueda de los valores en una tabla.

- Incluya, a continuación, el código del fichero `seno.cpp` con los métodos de la clase Seno.
- Explique qué método se ha seguido para asignar un valor a la señal a partir de los contenidos en la tabla,
  e incluya una gráfica en la que se vean claramente (use pelotitas en lugar de líneas) los valores de la
  tabla y los de la señal generada.
- Si ha implementado la síntesis por tabla almacenada en fichero externo, incluya a continuación el código
  del método `command()`.

### Efectos sonoros.

- Incluya dos gráficas en las que se vean, claramente, el efecto del trémolo y el vibrato sobre una señal
  sinusoidal. Deberá explicar detalladamente cómo se manifiestan los parámetros del efecto (frecuencia e
  índice de modulación) en la señal generada (se valorará que la explicación esté contenida en las propias
  gráficas, sin necesidad de mucha *literatura*).
- Si ha generado algún efecto por su cuenta, explique en qué consiste, cómo lo ha implementado y qué
  resultado ha producido. Incluya, en el directorio `work/ejemplos`, los ficheros necesarios para apreciar
  el efecto, e indique, a continuación, la orden necesaria para generar los ficheros de audio usando el
  programa `synth`.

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

---

# Memoria de la práctica — Requesens y Sotres

## 1. Gestión del tiempo y MIDI

Se ha compilado la práctica con make release y convertido
Hawaii5-0 mediante midi2sco. Se utilizan 16 canales.
La canción comienza con golpes repetidos de intensidad
generalmente creciente.

## 2. Envolvente ADSR

| Instrumento | A (s) | D (s) | S | R (s) |
|---|---:|---:|---:|---:|
| Genérico | 0.05 | 0.15 | 0.50 | 0.15 |
| Percusivo | 0.005 | 0.35 | 0 | 0.08 |
| Plano | 0.03 | 0.01 | 0.85 | 0.04 |

### Envolvente genérica

![ADSR](work/graficas/adsr_generica.png)

### Percusivo con tecla mantenida

![Percusivo largo](work/graficas/adsr_percusiva_larga.png)

### Percusivo con liberación anticipada

![Percusivo corto](work/graficas/adsr_percusiva_corta.png)

### Instrumento plano

![ADSR plana](work/graficas/adsr_plano.png)

## 3. Instrumentos Dumb y Seno

Se conserva InstrumentDumb y se implementa Seno
como instrumento independiente.

La frecuencia fundamental se calcula mediante:

f0 = 440 · 2^((nota - 69)/12)

El incremento de fase en la tabla es N·f0/Fs.
Se utiliza interpolación lineal e indexación circular.

La amplitud RMS de las componentes superiores a 3000 Hz
se reduce de 0.004953 a 0.000103, aproximadamente 33.6 dB.

![Interpolación](work/graficas/tabla_interpolacion.png)

### Código de Seno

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

  /*
    You can use the class keyvalue to parse "param" and configure your instrument.
    Take a Look at keyvalue.h
  */
  KeyValue kv(param);
  int N;

 if (!kv.to_int("N", N) || N < 2)
    N = 40; //default value

  //Create a tbl with one period of a sinusoidal wave
  tbl.resize(N);
  float phase = 0, step = 2 * M_PI /(float) N;
  index = 0;
  for (int i=0; i < N ; ++i) {
    tbl[i] = sin(phase);
    phase += step;
  }
}


void Seno::command(long cmd, long note, long vel) {
  if (cmd == 9) {		//'Key' pressed: attack begins
    bActive = true;
    float f0 = 440 * pow(2,(note - 69.)/12.);
    this->step = this->tbl.size()*f0/SamplingRate;
    this->phase = 0;
    adsr.start();
	A = vel / 127.;
  }
  else if (cmd == 8) {	//'Key' released: sustain ends, release begins
    adsr.stop();
  }
  else if (cmd == 0) {	//Sound extinguished without waiting for release to end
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

  for (unsigned int i = 0; i < x.size(); ++i) {
    // Linear interpolation between consecutive samples
    unsigned int k0 = (unsigned int) this->phase;
    unsigned int k1 = (k0 + 1) % tbl.size();

    float alpha = this->phase - k0;

    x[i] = A * ((1.0f - alpha) * tbl[k0] + alpha * tbl[k1]);

    // Update phase and preserve continuity
    this->phase += this->step;

    while (this->phase >= tbl.size()) {
        this->phase -= tbl.size();
    }
}
  adsr(x); //apply envelope to x and update internal status of ADSR

  return x;
}

~~~

### Tablas externas

FicTabla carga un periodo de señal desde un fichero WAV.

~~~cpp
void FicTabla::command(long cmd, long note, long vel) {
  if (cmd == 9) {		//'Key' pressed: attack begins
    bActive = true;
    float f0 = 440 * pow(2,(note - 69.)/12.);
    this->step = this->tbl.size()*f0/SamplingRate;
    this->phase = 0;
    adsr.start();
	A = vel / 127.;
  }
  else if (cmd == 8) {	//'Key' released: sustain ends, release begins
    adsr.stop();
  }
  else if (cmd == 0) {	//Sound extinguished without waiting for release to end
    adsr.end();
  }
}
~~~

### Sampler

Reproduce muestras completas de percusión sin modificar
su pitch ni aplicar ADSR. Ignora NoteOff y finaliza
cuando se agotan las muestras almacenadas.

## 4. Efectos sonoros

### Trémolo

Frecuencia de modulación de 6 Hz, A=0.2.
Periodo de 167 ms y ganancia entre 0.8 y 1.

![Trémolo](work/graficas/tremolo.png)

### Vibrato

Frecuencia de modulación de 8 Hz y desviación
descendente máxima de 0.5 semitonos.

![Vibrato](work/graficas/vibrato.png)

### Efectos adicionales

- Distorsión: saturación suave con tangente hiperbólica.
- Chorus: retardo variable de 20 ms y profundidad de 6 ms.
- Flanger: retardo de 3 ms, profundidad de 2 ms
  y realimentación de 0.3.

Chorus y Flanger utilizan un búfer circular e interpolación.

| Efecto | RMS de la diferencia |
|---|---:|
| Trémolo | 0.014677 |
| Vibrato | 0.204218 |
| Distorsión | 0.230919 |
| Chorus | 0.087188 |
| Flanger | 0.092010 |

Comandos desde work/ejemplos:

~~~sh
synth -e distorsion.orc seno.orc doremi_distorsion.sco doremi_distorsion.wav
synth -e chorus_flanger.orc seno.orc doremi_chorus.sco doremi_chorus.wav
synth -e chorus_flanger.orc seno.orc doremi_flanger.sco doremi_flanger.wav
~~~

## 5. Síntesis FM

Se implementa SenoFM con los parámetros N1, N2 e I.

fc = N1 · f0

fm = N2 · f0

I se expresa en semitonos de desviación ascendente.

beta = (fc/fm) · (2^(I/12) - 1)

Se incorpora I_peak para variar la modulación
en función de la envolvente.

### Vibrato mediante FM

N1=1, N2=0.0181818 e I=0.5 semitonos.

Para una nota de 440 Hz, fm=8 Hz.

![Vibrato FM](work/graficas/fm_vibrato.png)

### Clarinete

Relación N1:N2 de 3:2, con índice de modulación
variable y envolvente adaptada a la escala.

![Clarinete](work/graficas/clarinete.png)

[Audio del clarinete](work/doremi/clarinete.wav)

### Campana

Relación N1:N2 de 1:1.4, ataque rápido y caída progresiva.

![Campana](work/graficas/campana.png)

[Audio de la campana](work/doremi/campana.wav)

Comandos desde work/doremi:

~~~sh
synth clarinete.orc doremi.sco clarinete.wav
synth campana.orc doremi.sco campana.wav
~~~

## 6. Orquestación musical

### Toy Story

Se utilizan dos instrumentos FM independientes,
uno como solista y otro como bajo.

Comandos desde work/music:

~~~sh
synth -b 120 -t 120 -g 0.08 toystory_final.orc toystory.sco toystory_final_raw.wav
sox toystory_final_raw.wav toystory_final.wav gain -n -3
~~~

[Audio de Toy Story](work/music/toystory_final.wav)

### Composición adicional

Composición con melodía, bajo y percusión,
utilizando FicTabla y Sampler.

~~~sh
synth -b 112 -t 120 -g 0.25 conjunto.orc conjunto.sco conjunto.wav
~~~

[Audio de la composición](work/music/conjunto.wav)

## 7. Conclusiones

Se han implementado cinco instrumentos nuevos y tres
efectos adicionales, incluyendo las ampliaciones de
interpolación lineal, tablas externas, sampler,
distorsión, chorus y flanger.
