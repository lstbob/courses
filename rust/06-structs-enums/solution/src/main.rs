#[derive(Debug, Clone)]
enum Token {
    Number(f64),
    Str(String),
    Bool(bool),
    Null,
    Ident(String),
}

#[derive(Debug)]
enum ParseError {
    Empty,
    Unknown(String),
}

fn parse_token(s: &str) -> Result<Token, ParseError> {
    let s = s.trim();
    if s.is_empty() {
        return Err(ParseError::Empty);
    }
    match s {
        "true" => Ok(Token::Bool(true)),
        "false" => Ok(Token::Bool(false)),
        "null" => Ok(Token::Null),
        _ => {
            if let Ok(n) = s.parse::<f64>() {
                Ok(Token::Number(n))
            } else if s.len() >= 2 && s.starts_with('"') && s.ends_with('"') {
                Ok(Token::Str(s[1..s.len() - 1].to_string()))
            } else if s.chars().all(|c| c.is_ascii_alphanumeric() || c == '_') {
                Ok(Token::Ident(s.to_string()))
            } else {
                Err(ParseError::Unknown(s.to_string()))
            }
        }
    }
}

fn parse_line(line: &str) -> Result<Vec<Token>, ParseError> {
    let mut tokens = Vec::new();
    for word in line.split_whitespace() {
        let t = parse_token(word)?;
        tokens.push(t);
    }
    Ok(tokens)
}

fn describe(t: &Token) -> String {
    match t {
        Token::Number(n) => format!("number {n}"),
        Token::Str(s) => format!("string \"{s}\""),
        Token::Bool(b) => format!("bool {b}"),
        Token::Null => "null".to_string(),
        Token::Ident(s) => format!("ident {s}"),
    }
}

fn main() {
    let input = "42 true null \"hello\" x_1 @bad";
    match parse_line(input) {
        Ok(tokens) => {
            for t in &tokens {
                println!("{}", describe(t));
            }
        }
        Err(ParseError::Empty) => println!("error: empty token"),
        Err(ParseError::Unknown(s)) => println!("error: unknown token {s}"),
    }
}
