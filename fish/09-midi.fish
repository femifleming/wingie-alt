{ ; midi: play the Wingie from MIDI: the note tunes the ring, held notes rain dust
  (out (ring (plus (in) (times 6 (mvel) (dust (plus 20 (times 50 (mgate))))))
             (mnote) 0))
}
