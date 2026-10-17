use std::io::{self, Read};

fn main() {
    let mut input = String::new();
    io::stdin().read_to_string(&mut input).unwrap();
    let mut iter = input.split_whitespace();

    let n: usize = iter.next().unwrap().parse().unwrap();
    let mut a: usize = iter.next().unwrap().parse().unwrap();

    let mut len = Vec::with_capacity(n);
    let mut max_length = 0;

    for _ in 0..n {
        let length: usize = iter.next().unwrap().parse().unwrap();
        max_length = max_length.max(length);
        len.push(length);
    }

    a = a.min(max_length);

    let mut left = vec![0i64; a + 1];
    let mut right = vec![0i64; a + 1];

    let mut complete: i64 = 0;

    for &length in &len {
        let mut balance: i64 = 0;
        let mut min_prefix: i64 = 0;

        for _ in 0..length {
            let moment = iter.next().unwrap();

            if moment == "Idea" {
                balance += 1;
            } else {
                balance -= 1;
            }

            min_prefix = min_prefix.min(balance);
        }

        // Already balanced
        if balance == 0 && min_prefix == 0 {
            complete += 1;
        }
        // Can be the first question
        else if balance > 0 && min_prefix == 0 {
            let k = balance as usize;
            if k <= a {
                left[k] += 1;
            }
        }
        // Can be the second question
        else if balance < 0 && min_prefix == balance {
            let k = (-balance) as usize;
            if k <= a {
                right[k] += 1;
            }
        }
    }

    let mut ans = complete * (complete - 1);

    for k in 1..=a {
        ans += left[k] * right[k];
    }

    println!("{}", ans);
}
