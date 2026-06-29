// TODO: Implement shout(chars: &mut [char]) that uppercases every ASCII
//       character in place. Use `chars.iter_mut()` and `make_ascii_uppercase()`.

// TODO: Implement reverse(chars: &mut [char]) that reverses the slice in place
//       with two indices (start/end) and `chars.swap(start, end)`. Guard against
//       empty/single-element slices.

// TODO: Implement count_alpha(chars: &[char]) -> usize using a SHARED borrow.
//       Use `chars.iter().filter(|c| c.is_ascii_alphabetic()).count()`.

fn main() {
    let mut chars: Vec<char> = "hello".chars().collect();

    // TODO: Call shout(&mut chars) and print the result.
    //       Collect the chars back into a String with: chars.iter().collect::<String>()

    // TODO: Call reverse(&mut chars) and print.

    // TODO: Call count_alpha(&chars) and print. (shared borrow — caller keeps access)

    // TODO (Exercise 4): Uncomment to provoke the borrow checker.
    //   let shared = &chars;
    //   shout(&mut chars);
    //   println!("{:?}", shared);
}
