{ ; pleasantly drunk, with wings: random pulses and wind ring the
  ; Wingie, then two Coco delays
  ; with different clocks left and right make a pseudo reverb
  (left  (plus (ring (plus (times 6 (dust (wheel -40 20 -10)))
                           (times (leak (noise) 60) (wheelb -70 0.6 0.6))
                           (mic))
                     (note) 0)
               (coco (ring) 0.33 0.6)))
  (right (plus (ringb (plus (times 6 (dustb (wheelc -47 20 -12)))
                            (times (leakb (noise) 55) (wheeld -63 0.6 0.6))
                            (micb))
                      (noteb) 2)
               (cocob (ringb) 0.41 0.55)))
}
