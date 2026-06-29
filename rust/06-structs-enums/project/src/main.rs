// TODO: Define `Token` (derive Debug, Clone) with variants:
//         Number(f64), Str(String), Bool(bool), Null, Ident(String)

// TODO: Define `ParseError` (derive Debug) with variants: Empty, Unknown(String)

// TODO: Implement parse_token(s: &str) -> Result<Token, ParseError>.
//   - trim s; if empty -> Err(ParseError::Empty)
//   - "true"/"false" -> Bool, "null" -> Null
//   - s.parse::<f64>() ok -> Number
//   - starts and ends with '"' and len >= 2 -> Str (inner contents)
//   - all chars alphanumeric or '_' -> Ident
//   - otherwise -> Err(ParseError::Unknown(s.to_string()))

// TODO: Implement parse_line(line: &str) -> Result<Vec<Token>, ParseError>.
//   Split on whitespace; parse each word with parse_token(word)?; push to a Vec.
//   The `?` propagates the first Err immediately.

// TODO: Implement describe(t: &Token) -> String using `match`.
//   e.g. Number(n) -> format!("number {n}"), Str(s) -> format!("string \"{s}\""), ...

fn main() {
    let input = "42 true null \"hello\" x_1 @bad";
    // TODO: match on parse_line(input):
    //   Ok(tokens) -> for each token, println!("{}", describe(t))
    //   Err(ParseError::Empty)        -> println!("error: empty token")
    //   Err(ParseError::Unknown(s))   -> println!("error: unknown token {s}")
}
