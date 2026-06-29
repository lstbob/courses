use std::f64::consts::PI;

// TODO: Define `trait Shape` with:
//   fn area(&self) -> f64;
//   fn name(&self) -> &'static str { "shape" }   // default

// TODO: Define structs Circle { radius: f64 }, Rectangle { width, height }, Square { side }.
//       impl Shape for each (override name; area = pi r^2 / w*h / s^2).

// TODO: Implement render_generic<T: Shape>(s: &T) printing name + area (compile-time).

// TODO: Implement render_dyn(s: &dyn Shape) printing name + area (runtime/vtable).

// TODO: impl From<f64> for Circle (radius -> Circle).

fn main() {
    // TODO: Create one of each shape; call render_generic on each.

    // TODO: Build Vec<Box<dyn Shape>> of MIXED shapes and render_dyn each.
    //       Include one made via Circle::from(9.0) (the From impl).
}
