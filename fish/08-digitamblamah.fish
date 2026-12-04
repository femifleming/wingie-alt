{ ; digitamblamah: binary sequences trigger short tones; the two
  ; registers also FM an oscillator that runs through the Coco
  (left  (ring (times 6 (pulse -6) (rungler (pulse) (square -11)))
               (plus (note) (times 12 (rungler))) 0))
  (right (ringb (times 6 (pulseb -5.5) (runglerb (pulseb) (squareb -13)))
                (plus (noteb) (times 12 (runglerb))) 0))
  (out (times 0.3 (coco (sine (plus 72 (times 24 (rungler) (runglerb)))) 0.2 0.4)))
}
