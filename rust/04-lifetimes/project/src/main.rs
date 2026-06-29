// TODO: Implement longest<'a>(a: &'a str, b: &'a str) -> &'a str.
//       Return whichever slice is longer (a on ties).
//       The lifetime 'a ties the return to the lifetimes of both inputs.

// TODO: Implement parse_kv(line: &str) -> Option<(&str, &str)>.
//       Split "key=value" into two borrowed slices pointing INTO line.
//       Use line.find('=')?  and slice with &line[..eq] / &line[eq+1..].
//       (Lifetime elision handles the lifetimes — no annotations needed.)

// TODO: Define Config<'a> { name: &'a str, value: &'a str }.
//       A struct that borrows string data must carry a lifetime parameter.

fn main() {
    let a = "short";
    let b = "longer string";
    // TODO: println!("longest: {}", longest(a, b));

    let raw = String::from("host=example.com");
    // TODO: let (k, v) = parse_kv(&raw).unwrap();
    // TODO: let cfg = Config { name: k, value: v };
    //       println!("{} = {}", cfg.name, cfg.value);

    // TODO (Exercise 4): annotate a &'static str explicitly.
    // let forever: &'static str = "I am 'static";
    // println!("{forever}");
}
