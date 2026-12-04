{ ; lights: a ring that hears itself: its own output fed back through a leak.
  ; Mix fader = feedback amount. the LEDs follow the sound
  (out (times 0.5 (lights (ring (plus (mic) (soft (times (bar) 15 (leak (ring) 70)))) (note) 2))))
}
