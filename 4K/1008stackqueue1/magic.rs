use std::io::{self, Read};

struct FastInput<R> {
    reader: R,
    buffer: [u8; 262144],
    position: usize,
    length: usize,
    negative: [u8; 6],
}

impl<R: Read> FastInput<R> {
    fn new(reader: R) -> Self {
        Self {
            reader,
            buffer: [0; 262144],
            position: 0,
            length: 0,
            negative: [0; 6],
        }
    }

    #[inline]
    fn read_byte(&mut self) -> u8 {
        if self.position == self.length {
            self.length = self.reader.read(&mut self.buffer).unwrap();
            self.position = 0;
            if self.length == 0 {
                return 0;
            }
        }
        let byte = self.buffer[self.position];
        self.position += 1;
        byte
    }

    fn read_number(&mut self) -> usize {
        let mut byte = self.read_byte();
        while byte != 0 && byte <= b' ' {
            byte = self.read_byte();
        }
        let mut value = 0;
        while byte.is_ascii_digit() {
            value = value * 10 + usize::from(byte - b'0');
            byte = self.read_byte();
        }
        value
    }

    fn read_sequence(&mut self, mut remaining: usize) -> (i64, i64) {
        let mut balance = 0i64;
        let mut min_prefix = 0i64;
        while remaining > 0 {
            let batch = remaining.min((self.length - self.position) / 7);
            let mut position = self.position;
            let mut consumed = 0;
            while consumed < batch {
                // SAFETY: the batch reserves seven bytes per token. Each
                // successful iteration advances by at most seven bytes.
                let token = unsafe { self.buffer.get_unchecked(position..position + 7) };
                if token[0] == b'I' {
                    if &token[..4] != b"Idea" || token[4] > b' ' {
                        break;
                    }
                    position += 5;
                    balance += 1;
                } else {
                    if token[..6] != self.negative || token[6] > b' ' {
                        break;
                    }
                    position += 7;
                    balance -= 1;
                    min_prefix = min_prefix.min(balance);
                }
                consumed += 1;
            }
            self.position = position;
            remaining -= consumed;
            if consumed < batch || batch == 0 {
                balance += if self.read_idea_slow() { 1 } else { -1 };
                min_prefix = min_prefix.min(balance);
                remaining -= 1;
            }
        }
        (balance, min_prefix)
    }

    #[cold]
    fn read_idea_slow(&mut self) -> bool {
        let mut byte = self.read_byte();
        while byte != 0 && byte <= b' ' {
            byte = self.read_byte();
        }
        let mut token = [0; 6];
        let mut length = 0;
        while byte > b' ' {
            if length < token.len() {
                token[length] = byte;
            }
            length += 1;
            byte = self.read_byte();
        }
        // Cache a six-byte negative token for fixed-width comparisons.
        // Other tokens and buffer crossings still use this general parser.
        if length == 6 {
            self.negative = token;
        }
        length == 4 && &token[..4] == b"Idea"
    }
}

fn main() {
    let stdin = io::stdin();
    let mut input = FastInput::new(stdin.lock());
    let n = input.read_number();
    let mut a = input.read_number();
    let mut lengths = Vec::with_capacity(n);
    let mut max_length = 0;
    for _ in 0..n {
        let length = input.read_number();
        max_length = max_length.max(length);
        lengths.push(length);
    }
    a = a.min(max_length);

    let mut left = vec![0u32; a + 1];
    let mut right = vec![0u32; a + 1];
    let mut complete = 0u64;
    for length in lengths {
        let (balance, min_prefix) = input.read_sequence(length);
        if balance == 0 && min_prefix == 0 {
            complete += 1;
        } else if balance > 0 && min_prefix == 0 {
            let k = balance as usize;
            if k <= a {
                left[k] += 1;
            }
        } else if balance < 0 && min_prefix == balance {
            let k = (-balance) as usize;
            if k <= a {
                right[k] += 1;
            }
        }
    }

    let mut answer = complete * complete.saturating_sub(1);
    for k in 1..=a {
        answer += u64::from(left[k]) * u64::from(right[k]);
    }
    println!("{answer}");
}
