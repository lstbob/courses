use std::collections::HashMap;

// TODO: Implement first_word(s: &str) -> &str.
//       Return the slice up to the first whitespace char, or the whole string
//       if there is none. Use s.find(char::is_whitespace) and slicing.

// TODO: Implement word_count(text: &str) -> HashMap<&str, usize>.
//       Use text.split_whitespace() and counts.entry(word).or_insert(0) += 1.
//       The returned map's keys BORROW from text (no per-word allocation).

fn main() {
    let text = "the quick brown fox the lazy dog the quick";

    // TODO: println!("first word: {}", first_word(text));

    // TODO: let counts = word_count(text);
    //       let mut sorted: Vec<_> = counts.into_iter().collect();
    //       sorted.sort_by(|a, b| b.1.cmp(&a.1));
    //       for (word, n) in &sorted { println!("{word}: {n}"); }

    // TODO: Show one String -> &str and one &str -> String conversion.
}
