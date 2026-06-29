use std::env;
use std::error::Error;
use std::fs;
use std::process;

// TODO: struct Config { query: String, file_path: String, ignore_case: bool }

// TODO: parse_config(args: &[String]) -> Result<Config, &'static str>
//   - need at least 3 args (program, query, file) else Err("usage: ...")
//   - query = args[1].clone(), file_path = args[2].clone()
//   - ignore_case = env::var("IGNORE_CASE") is "1" (unwrap_or(false))

// TODO: search<'a>(query: &str, contents: &'a str) -> Vec<&'a str>
//   case-sensitive: contents.lines().filter(|l| l.contains(query)).collect()

// TODO: search_case_insensitive<'a>(query: &str, contents: &'a str) -> Vec<&'a str>
//   lowercase both the query and each line before comparing.

// TODO: run(config: &Config) -> Result<(), Box<dyn Error>>
//   - let contents = fs::read_to_string(&config.file_path)?;
//   - pick search vs search_case_insensitive on config.ignore_case
//   - print each result line

fn main() {
    // TODO: collect args, parse_config, on Err -> eprintln + exit(1)
    // TODO: if let Err(e) = run(&config) { eprintln!("error: {e}"); exit(1); }
}
