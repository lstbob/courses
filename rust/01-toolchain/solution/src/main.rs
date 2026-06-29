use std::env;

fn main() {
    let mut args = env::args();
    args.next();

    match args.next() {
        Some(name) => println!("Hello, {name}!"),
        None => println!("Hello, world!"),
    }
}
