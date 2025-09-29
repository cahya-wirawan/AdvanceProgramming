state = 0xDEADBEEFCAFEBABE1234567890ABCDEF  # (128 bits)

for i in range(1000):
    print(state & 1, end = '')
    
    # XOr bits for taps: 0, 1, 2, 7
    newbit = (state ^ (state >> 1) ^ (state >> 2) ^ (state >> 7)) & 1 

    # shift and set newbit to the left
    state = (state >> 1) | (newbit << 127) 