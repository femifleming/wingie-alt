{ ; underpass: noise decides each 16th: 1 plays, 0 rests. left and right clocks
  ; differ slightly so the loops phase (a tiny Four Bit Modulo)
  (left  (ring (times 6 (pulse 0) (gt (sh (noise) (pulse)) 0))
               (togo (pulsec -26) (dust -50) 60 63 67 70 72) 0))
  (right (ringb (times 6 (pulseb 0.3) (gt (shb (noise) (pulseb)) 0))
                (togob (pulsed -27) (dustb -50) 36 43 48 39) 0))
}
