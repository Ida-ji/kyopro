use proconio::input;
use rand::prelude::*;
use rand_chacha::ChaCha20Rng;

const N: usize = 60;
const MAX_VALUE: u64 = 1 << 20;
const SCORE_UNIT: u32 = 1_000;

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Input {
    pub n: usize,
    pub target: u64,
}

impl std::fmt::Display for Input {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        writeln!(f, "{} {}", self.n, self.target)
    }
}

pub fn parse_input(text: &str) -> Input {
    let source = proconio::source::once::OnceSource::from(text);
    input! { from source, n: usize, target: u64 }
    Input { n, target }
}

#[derive(Clone, Debug, Default)]
pub struct GenOption;

impl GenOption {
    pub fn set_i32(&mut self, name: &str, _value: i32) -> Result<(), String> {
        Err(format!("Unknown generator option: {name}"))
    }
}

pub fn generate(seed: u64, _option: &GenOption) -> Input {
    let mut rng = ChaCha20Rng::seed_from_u64(seed);
    loop {
        let target = rng.random::<u64>() >> (64 - N);
        if target != 0 {
            return Input { n: N, target };
        }
    }
}

#[derive(Clone, Debug)]
pub struct Output {
    pub k: usize,
    pub cards: Vec<usize>,
}

pub fn parse_output(input: &Input, text: &str) -> Result<Output, String> {
    let mut tokens = text.split_whitespace();
    let mut read_value = || {
        let token = tokens.next().ok_or("missing value")?;
        let value = token.parse::<u64>().map_err(|_| "expected an integer")?;
        if !(1..=MAX_VALUE).contains(&value) {
            return Err("value must be between 1 and 1048576");
        }
        Ok(value as usize)
    };
    let k = read_value().map_err(|err| format!("k: {err}"))?;
    let mut cards = Vec::new();
    for i in 0..input.n {
        cards.push(read_value().map_err(|err| format!("a[{i}]: {err}"))?);
    }
    if tokens.next().is_some() {
        return Err("Extra tokens after the last card".to_owned());
    }
    Ok(Output { k, cards })
}

fn ceil_scaled_log2(value: u64, scale: u32) -> i64 {
    let scale = u128::from(scale);
    let exponent = value.ilog2();
    let integer = u128::from(exponent) * scale;
    if value.is_power_of_two() {
        return integer as i64;
    }
    const ONE: u128 = 1 << 96;
    const HALF_MASK: u128 = (1 << 48) - 1;
    let mut x = u128::from(value) << (96 - exponent);
    let mut fraction = 0u128;
    for _ in 0..90 {
        let (hi, lo) = (x >> 48, x & HALF_MASK);
        x = hi * hi + ((2 * hi * lo + ((lo * lo) >> 48)) >> 48);
        fraction <<= 1;
        if x >= 2 * ONE {
            x >>= 1;
            fraction += 1;
        }
    }
    (integer + ((fraction * scale) >> 90) + 1) as i64
}

fn score(target: u64, count: u64, k: usize) -> i64 {
    let difference = count.abs_diff(target);
    if difference == 0 {
        i64::from(260 * SCORE_UNIT) - ceil_scaled_log2(k as u64, 10 * SCORE_UNIT)
    } else {
        i64::from(60 * SCORE_UNIT) - ceil_scaled_log2(difference + 1, SCORE_UNIT)
    }
}

pub struct Evaluation {
    pub counts: Vec<u64>,
    verdict: Result<i64, String>,
}

impl Evaluation {
    pub fn verdict(&self) -> &Result<i64, String> {
        &self.verdict
    }
}

pub fn evaluate(input: &Input, out: &Output) -> Evaluation {
    evaluate_distribution(input, out, out.k).0
}

fn evaluate_distribution(input: &Input, out: &Output, limit: usize) -> (Evaluation, Vec<u64>) {
    let limit = limit.max(out.k).min(out.cards.iter().sum());
    let score_threshold = out.k.min(limit);
    let mut dp = vec![1u64; limit + 1];
    let mut counts = vec![1];
    for &card in &out.cards {
        for j in (card..=limit).rev() {
            dp[j] += dp[j - card];
        }
        counts.push(dp[score_threshold]);
    }
    let evaluation = Evaluation {
        counts,
        verdict: Ok(score(input.target, dp[score_threshold], out.k)),
    };
    (evaluation, dp)
}

pub mod vis;
