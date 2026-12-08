use super::*;
use svg::node::element::path::Data;
use svg::node::element::{
    Circle, Definitions, Group, Line, LinearGradient, Path, Rectangle, Stop, Style, Text, Title,
};

#[derive(Clone, Debug)]
pub struct VisOption {
    pub t: usize,
}

impl Default for VisOption {
    fn default() -> Self {
        Self { t: usize::MAX }
    }
}

impl VisOption {
    pub fn set_bool(&mut self, name: &str, _value: bool) -> Result<(), String> {
        Err(format!("Unknown visualizer option: {name}"))
    }
    pub fn set_i32(&mut self, name: &str, _value: i32) -> Result<(), String> {
        Err(format!("Unknown visualizer option: {name}"))
    }
    pub fn set_string(&mut self, name: &str, _value: &str) -> Result<(), String> {
        Err(format!("Unknown visualizer option: {name}"))
    }
}

pub struct VisData {
    k: usize,
    evaluation: Evaluation,
    thresholds: Vec<usize>,
    distribution: Vec<u64>,
}

impl VisData {
    pub fn new(input: &Input, output: Output) -> Self {
        let max_sum = output.cards.iter().sum::<usize>().min(MAX_VALUE as usize);
        let columns = max_sum.min((RIGHT - LEFT) as usize);
        let mut thresholds: Vec<_> = (0..=columns)
            .map(|i| (i * max_sum).div_ceil(columns.max(1)))
            .collect();
        thresholds.extend((0..=max_sum).step_by(sum_tick_step(max_sum)));
        if output.k <= max_sum {
            thresholds.push(output.k);
        }
        thresholds.sort_unstable();
        thresholds.dedup();
        let (evaluation, dp) = evaluate_distribution(input, &output, max_sum);
        let distribution = thresholds.iter().map(|&sum| dp[sum]).collect();
        Self {
            k: output.k,
            evaluation,
            thresholds,
            distribution,
        }
    }

    pub fn verdict(&self) -> &Result<i64, String> {
        self.evaluation.verdict()
    }
}

pub fn get_max_turn(_input: &Input, _data: &VisData, _option: &VisOption) -> usize {
    0
}

pub struct VisResult {
    pub svg: String,
}

const WIDTH: i32 = 1130;
const HEIGHT: i32 = 386;
const SIDEBAR_X: i32 = 24;
const METRIC_WIDTH: i32 = 300;
const DIVIDER_X: i32 = SIDEBAR_X + METRIC_WIDTH + 20;
const LEFT: i32 = DIVIDER_X + 120;
const RIGHT: i32 = WIDTH - 34;
const TOP: i32 = 58;
const BOTTOM: i32 = HEIGHT - 48;
const MAX_COUNT: u64 = 1 << 60;
const FULL_BAR_SCORE: i64 = 75 * SCORE_UNIT as i64;
const INK: &str = "#173047";
const MUTED: &str = "#435b6d";
const TEAL: &str = "#087b75";
const AMBER: &str = "#aa530b";

fn text(x: i32, y: i32, size: i32, value: impl ToString) -> Text {
    Text::new(value.to_string())
        .set("x", x)
        .set("y", y)
        .set("font-size", size)
}

fn line(x1: i32, y1: i32, x2: i32, y2: i32, color: &str) -> Line {
    Line::new()
        .set("x1", x1)
        .set("y1", y1)
        .set("x2", x2)
        .set("y2", y2)
        .set("stroke", color)
}

fn metric(y: i32, label: &str, value: impl ToString, color: &str) -> Group {
    let mut digits = value.to_string();
    let mut end = digits.len();
    while end > 3 {
        end -= 3;
        digits.insert(end, ',');
    }
    Group::new()
        .set("style", "user-select:text;cursor:text")
        .add(text(SIDEBAR_X, y, 15, label).set("fill", "black"))
        .add(
            text(SIDEBAR_X, y + 28, 19, digits)
                .set("font-weight", 600)
                .set("fill", color),
        )
}

fn error_color(error: u64) -> String {
    let stops: [(u64, [u8; 3]); 5] = [
        (0, [198, 40, 50]),
        (1_000, [180, 81, 0]),
        (1_000_000, [138, 111, 0]),
        (1_000_000_000, [20, 122, 65]),
        (1_000_000_000_000, [36, 102, 189]),
    ];
    let mut color = stops.last().unwrap().1;
    for (&(low, from), &(high, to)) in stops.iter().zip(&stops[1..]) {
        if error <= high {
            let start = (low as f64).ln_1p();
            let ratio = ((error as f64).ln_1p() - start) / ((high as f64).ln_1p() - start);
            color = std::array::from_fn(|i| {
                let a = f64::from(from[i]);
                (a + ratio * (f64::from(to[i]) - a)).round() as u8
            });
            break;
        }
    }
    let [r, g, b] = color;
    format!("#{r:02x}{g:02x}{b:02x}")
}

fn score_bar(points: i64, color: &str) -> Group {
    let displayed = points.clamp(0, FULL_BAR_SCORE);
    let width = f64::from(METRIC_WIDTH) * displayed as f64 / FULL_BAR_SCORE as f64;
    let marker_x = SIDEBAR_X + METRIC_WIDTH * 4 / 5;
    let top = 346;
    let height = 10;
    let track = Rectangle::new()
        .set("x", SIDEBAR_X)
        .set("y", top)
        .set("width", METRIC_WIDTH)
        .set("height", height)
        .set("rx", height / 2);
    let fill_end = f64::from(SIDEBAR_X) + width;
    let mut bar = Group::new()
        .set("role", "meter")
        .set("aria-label", "Score")
        .set("aria-valuemin", 0)
        .set("aria-valuemax", FULL_BAR_SCORE)
        .set("aria-valuenow", displayed)
        .set("aria-valuetext", format!("{points} points"))
        .add(Title::new(format!("Score: {points}")))
        .add(track.clone().set("fill", "#dce6e8"));
    let fill = if fill_end > f64::from(marker_x) {
        let stop = |offset, opacity| {
            Stop::new()
                .set("offset", offset)
                .set("stop-color", color)
                .set("stop-opacity", opacity)
        };
        let gradient = LinearGradient::new()
            .set("id", "score-tail")
            .set("gradientUnits", "userSpaceOnUse")
            .set("x1", marker_x)
            .set("x2", SIDEBAR_X + METRIC_WIDTH)
            .add(stop("0%", 1.0))
            .add(stop("100%", 0.0));
        bar = bar.add(Definitions::new().add(gradient));
        "url(#score-tail)"
    } else {
        color
    };
    bar.add(track.set("width", width).set("fill", fill))
        .add(line(marker_x, top, marker_x, top + height, "black").set("stroke-width", 2))
}

fn document() -> svg::Document {
    svg::Document::new()
        .set("id", "vis")
        .set("width", WIDTH)
        .set("height", HEIGHT)
        .set("viewBox", (0, 0, WIDTH, HEIGHT))
        .set("fill", INK)
        .add(Style::new(
            "text {font-family: sans-serif; font-variant-numeric: tabular-nums}",
        ))
        .add(
            Rectangle::new()
                .set("width", WIDTH)
                .set("height", HEIGHT)
                .set("fill", "white"),
        )
}

pub fn draw_parse_error(input: &Input, error: &str, _option: &VisOption) -> String {
    document()
        .add(metric(38, "Target S", input.target, "black"))
        .add(metric(118, "Cards (N)", input.n, INK))
        .add(
            text(SIDEBAR_X, 216, 18, format!("Invalid output — {error}"))
                .set("fill", "#9b2525")
                .set("style", "user-select:text;cursor:text"),
        )
        .to_string()
}

fn sum_tick_step(max_sum: usize) -> usize {
    let minimum = max_sum.div_ceil(8).max(1);
    let unit = 10usize.pow(minimum.ilog10());
    [unit, 2 * unit, 5 * unit, 10 * unit]
        .into_iter()
        .find(|&step| step >= minimum)
        .unwrap()
}

fn count_y(count: u64) -> i32 {
    let scaled = u128::from(count) * (BOTTOM - TOP) as u128;
    BOTTOM - ((scaled + u128::from(MAX_COUNT / 2)) / u128::from(MAX_COUNT)) as i32
}

fn distribution_chart(data: &VisData, target: u64, count_at_k: u64) -> Group {
    let max_sum = *data.thresholds.last().unwrap();
    let x =
        |sum: usize| LEFT + ((sum * (RIGHT - LEFT) as usize + max_sum / 2) / max_sum.max(1)) as i32;
    let step = sum_tick_step(max_sum);
    let mut chart = Group::new().add(text(LEFT, 32, 16, "Cumulative subset count"));
    for (i, label) in [
        "0",
        "2 × 10¹⁷",
        "4 × 10¹⁷",
        "6 × 10¹⁷",
        "8 × 10¹⁷",
        "1 × 10¹⁸",
    ]
    .into_iter()
    .enumerate()
    {
        let y = count_y(i as u64 * 200_000_000_000_000_000);
        chart = chart
            .add(line(LEFT, y, RIGHT, y, "#dce4e7"))
            .add(text(LEFT - 9, y + 4, 13, label).set("text-anchor", "end"));
    }
    chart = chart
        .add(line(LEFT, TOP, RIGHT, TOP, "#dce4e7"))
        .add(
            text(LEFT - 9, TOP + 4, 13, "≈1.153 × 10¹⁸")
                .set("text-anchor", "end")
                .add(Title::new(format!("2⁶⁰ = {MAX_COUNT}"))),
        )
        .add(line(LEFT, TOP, LEFT, BOTTOM, "#aab8bf"));
    for sum in (0..=max_sum).step_by(step) {
        chart = chart
            .add(line(x(sum), BOTTOM, x(sum), BOTTOM + 5, MUTED))
            .add(text(x(sum), BOTTOM + 21, 13, sum).set("text-anchor", "middle"));
    }
    chart = chart
        .add(
            text(
                (LEFT + RIGHT) / 2,
                HEIGHT - 8,
                14,
                format!("Sum threshold x (0–{max_sum})"),
            )
            .set("text-anchor", "middle"),
        )
        .add(
            line(LEFT, count_y(target), RIGHT, count_y(target), AMBER)
                .set("stroke-width", 2)
                .set("stroke-dasharray", "7 5")
                .add(Title::new(format!("Target S = {target}"))),
        );
    let mut previous_y = count_y(data.distribution[0]);
    let mut path = Data::new().move_to((LEFT, previous_y));
    for (&sum, &count) in data.thresholds.iter().zip(&data.distribution) {
        let y = count_y(count);
        if y != previous_y {
            path = path.horizontal_line_to(x(sum)).vertical_line_to(y);
            previous_y = y;
        }
    }
    chart = chart.add(
        Path::new()
            .set("d", path.horizontal_line_to(RIGHT))
            .set("fill", "none")
            .set("stroke", TEAL)
            .set("stroke-width", 2),
    );
    let k = data.k;
    if k <= max_sum {
        chart = chart
            .add(
                line(x(k), TOP, x(k), BOTTOM, MUTED)
                    .set("stroke-dasharray", "4 4")
                    .add(Title::new(format!("k = {k}"))),
            )
            .add(
                Circle::new()
                    .set("cx", x(k))
                    .set("cy", count_y(count_at_k))
                    .set("r", 5)
                    .set("fill", TEAL)
                    .add(Title::new(format!("Subset count at x = {k}: {count_at_k}"))),
            );
    }
    chart
}

pub fn vis(input: &Input, data: &VisData, option: &VisOption) -> VisResult {
    let points = match data.verdict() {
        Ok(points) => *points,
        Err(error) => {
            return VisResult {
                svg: draw_parse_error(input, error, option),
            };
        }
    };
    let count = *data.evaluation.counts.last().unwrap();
    let error = count.abs_diff(input.target);
    let color = error_color(error);
    let formula = if error == 0 {
        format!("= ⌊10³ × (260 − 10 × log₂({}))⌋", data.k)
    } else {
        format!("= ⌊10³ × (60 − log₂({error} + 1))⌋")
    };
    let doc = document()
        .add(metric(38, "Target S", input.target, "black"))
        .add(metric(118, "Subset Count", count, "black"))
        .add(text(SIDEBAR_X, 168, 14, format!("k = {}", data.k)).set("fill", MUTED))
        .add(metric(211, "Absolute Error", error, &color))
        .add(metric(275, "Score", points, INK))
        .add(
            text(SIDEBAR_X, 328, 14, formula)
                .set("fill", INK)
                .set("style", "user-select:text;cursor:text"),
        )
        .add(score_bar(points, &color))
        .add(line(DIVIDER_X, 20, DIVIDER_X, HEIGHT - 24, "#d4dfe2"))
        .add(distribution_chart(data, input.target, count));
    VisResult {
        svg: doc.to_string(),
    }
}
