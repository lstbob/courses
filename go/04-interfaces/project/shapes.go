package main

import (
	"fmt"
	"math"
)

// TODO: Define a Shape interface with Area() float64 and Perimeter() float64

// TODO: Define a Rectangle struct with Width and Height float64 fields
// TODO: Implement Shape for Rectangle (value receiver is fine)

// TODO: Define a Circle struct with Radius float64
// TODO: Implement Shape for Circle

// TODO: Define a Triangle struct with SideA, SideB, SideC float64
// TODO: Implement Shape for Triangle (use Heron's formula for area)

// TODO: Add compile-time checks:
//   var _ Shape = Rectangle{}
//   var _ Shape = Circle{}
//   var _ Shape = Triangle{}

func printShapeInfo(s Shape) {
	fmt.Printf("Area: %.2f, Perimeter: %.2f\n", s.Area(), s.Perimeter())
}

func main() {
	// TODO: Create a []Shape with one of each shape type
	// TODO: Iterate and call printShapeInfo for each
}
