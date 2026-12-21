#!/bin/bash
# Genera todos los .wav de la práctica. Uso: cd work && bash scripts/genera_audios.sh
set -e
export PATH=$HOME/PAV/bin:$PATH
cd "$(dirname "$0")/.."

cd adsr
synth generica.orc  nota.sco       generica.wav
synth percusiva.orc nota_larga.sco percusiva_mantenida.wav
synth percusiva.orc nota_corta.sco percusiva_soltada.wav
synth plana.orc     nota.sco       plana.wav
cd ../seno
synth dumb.orc ../doremi.sco doremi_dumb.wav
synth seno.orc ../doremi.sco doremi_seno.wav
synth fictabla.orc ../doremi.sco doremi_fictabla.wav
cd ../efectos
synth -e efectos.orc seno_plano.orc tremolo.sco tremolo.wav
synth -e efectos.orc seno_plano.orc vibrato.sco vibrato.wav
synth -e efectos.orc seno_plano.orc vibrato_grafica.sco vibrato_grafica.wav   # per a la gràfica
synth -e efectos.orc seno.orc doremi_efectos.sco doremi_efectos.wav
synth -e efectos.orc seno.orc doremi_fm.sco doremi_fm.wav
cd ../ejemplos
synth -e distorsion.orc seno.orc nota_distorsion.sco nota_distorsion.wav
synth seno.orc nota_distorsion.sco nota_sin_distorsion.wav
synth guitarra.orc ../doremi.sco doremi_sin_distorsion.wav
synth -e distorsion.orc guitarra.orc doremi_distorsion.sco doremi_distorsion.wav
cd ../fm
synth vibrato_fm.orc nota.sco vibrato_fm.wav
synth vibrato_fm_grafica.orc nota_grafica.sco vibrato_fm_grafica.wav   # per a la gràfica
cd ../doremi
synth clarinete.orc doremi.sco clarinete.wav
synth -g 0.25 campana.orc doremi_largo.sco campana.wav
synth metal.orc doremi.sco metal.wav
synth piano_fm.orc doremi.sco piano_fm.wav
synth -g 0.25 gong.orc doremi_largo.sco gong.wav
synth flauta.orc doremi.sco flauta.wav
synth organo.orc doremi.sco organo.wav
synth espada_laser.orc doremi.sco espada_laser.wav
cd ../music
synth -b 116 -g 0.25 -e toystory_efectos.orc toystory.orc toystory.sco toystory.wav
synth -b 163 -g 0.14 -e hawaii_efectos.orc hawaii.orc hawaii.sco hawaii.wav
synth -b 132 -g 0.25 -e political_science_efectos.orc political_science.orc political_science.sco political_science.wav
