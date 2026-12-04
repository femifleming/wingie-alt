{ ; wingie: the stock String mode written in fish
  ; keys pick the note, Mix fader = (bar), Decay fader sets ring decay
  (left  (plus (times (ring (mic) (note) 0) (bar))   (times (mic) (minus 1 (bar)))))
  (right (plus (times (ringb (micb) (noteb) 0) (bar)) (times (micb) (minus 1 (bar)))))
}
