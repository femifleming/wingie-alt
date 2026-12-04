{ ; bath: relabi pulses -> the Wingie -> a resonant filter -> two Coco
  ; delays, panned by one slow LFO and its inverse (verso / inverso)
  (left  (times 2.5 (coco (res (ring (plus (times 6 (relabi -18 0.7)) (mic)) (note) 1)
                           (wheel -50 18 80) 0.8)
                      0.45 0.5)
                (wheelb -48 0.5 0.5)))
  (right (times 2.5 (cocob (res) 0.52 0.5) (minus 1 (wheelb))))
}
