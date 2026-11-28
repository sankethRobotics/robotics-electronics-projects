# TL431 trip point
The TL431 reference is about 2.5V. With a divider R1 (top) and R2 (bottom):

    V_trip = 2.5 * (1 + R1 / R2)

For about 13V use R1 = 42k (39k + 3k) and R2 = 10k.

The TL431 output must drive a transistor stage that turns the series MOSFET off.
That stage depends on the parts chosen; design and bench-test it before connecting capacitors.
