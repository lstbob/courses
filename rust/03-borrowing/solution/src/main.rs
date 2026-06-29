fn shout(chars: &mut [char]) {
    for c in chars.iter_mut() {
        c.make_ascii_uppercase();
    }
}

fn reverse(chars: &mut [char]) {
    if chars.len() < 2 {
        return;
    }
    let mut start = 0;
    let mut end = chars.len() - 1;
    while start < end {
        chars.swap(start, end);
        start += 1;
        end -= 1;
    }
}

fn count_alpha(chars: &[char]) -> usize {
    chars.iter().filter(|c| c.is_ascii_alphabetic()).count()
}

fn main() {
    let mut chars: Vec<char> = "hello".chars().collect();

    shout(&mut chars);
    println!("after shout:   {}", chars.iter().collect::<String>());

    reverse(&mut chars);
    println!("after reverse: {}", chars.iter().collect::<String>());

    println!("alpha count:   {}", count_alpha(&chars));

    // Aliasing rule: many & OR one &mut, never both. Uncomment to see:
    // let shared = &chars;
    // shout(&mut chars);
    // println!("{:?}", shared);
}
