use std::cmp::Reverse;
use std::collections::BinaryHeap;
use std::io::{self, Read};

fn main() {
    let mut input = String::new();
    io::stdin().read_to_string(&mut input).unwrap();
    let mut iter = input.split_whitespace();

    let n: usize = iter.next().unwrap().parse().unwrap();

    let mut pq = BinaryHeap::<Reverse<i64>>::new();
    let mut sum: i64 = 0;

    for _ in 0..n {
        let a: i64 = iter.next().unwrap().parse().unwrap();

        sum += a;
        pq.push(Reverse(a));

        if sum < 0 {
            if let Some(Reverse(x)) = pq.pop() {
                sum -= x;
            }
        }
    }

    println!("{}", pq.len());
}
