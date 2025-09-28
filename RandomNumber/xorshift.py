
class xorshift_8bit():
    def __init__(self, seed=42):
        self.state = seed
        self.mask = 0xFF  # 8-bit mask

    def random(self):
        self.state ^= (self.state << 5) & self.mask
        self.state ^= (self.state >> 3) & self.mask
        self.state ^= (self.state << 4) & self.mask
        self.state &= self.mask  # Ensure state stays within 8 bits
        return self.state

if __name__ == "__main__":
    x = xorshift_8bit(123)
    for _ in range(5):
        print(x.random())