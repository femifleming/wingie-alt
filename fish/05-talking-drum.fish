{ ; talking drum: membranes squeezed by loudness: play louder, the drum talks higher
  (left  (ring (mic)  (plus (note) -12 (times 30 (leak (abs (mic)) 20))) 2))
  (right (ringb (micb) (plus (noteb) -12 (times 30 (leakb (abs (micb)) 20))) 2))
}
