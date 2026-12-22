Polygon Triangulation (Ear Clipping Algorithm)

A clean C++ implementation of the Ear Clipping triangulation algorithm for simple polygons, based on Chapter 1 of Joseph O'Rourke's Computational Geometry in C.

Overview

The program reads a simple polygon from a text file, triangulates it in O(n²) time using a doubly-linked circular list of vertices, and outputs the resulting internal diagonals.

Key Features

• Custom 2D Vector Math: Overloaded operators for 2D points (+, -, cross product *, and floating-point epsilon comparison).
• Geometric Predicates:
	• Orientation tests (ProdInt) with configurable floating-point tolerance (precision = 1e-5).
	• Visibility and interior angle checks (InCone) supporting both convex and reflex vertices.
	• Segment-to-segment intersection checks (Intersected), including collinear boundary cases (BetweenCollinear).
• Doubly-Linked List Topology: Vertex removal in O(1) time without reallocating memory or invalidating pointers.
• Error Handling: Detects degenerate inputs (fewer than 3 vertices) and invalid polygons (self-intersecting or clockwise-ordered vertices) to prevent infinite loops.

Project Structure

• CG_inC_1.cpp — Complete source code containing geometry primitives, predicates, file I/O, and the triangulation pipeline.
• polyline.txt — Input file containing vertex coordinates (X, Y) ordered counter-clockwise (CCW).
• result.txt — Output file listing the indices of vertex pairs forming internal diagonals.

Build & Run


Prerequisites

• A C++ compiler supporting C++11 or newer (g++, clang++, or MSVC).

Compilation

bash
g++ -std=c++17 -O2 CG_inC_1.cpp -o triangulate
Используйте код с осторожностью.

Usage

1. Create a polyline.txt file in the same directory as the executable with counter-clockwise vertex coordinates:text
0 0
4 0
2 1
4 4
Используйте код с осторожностью.
2. Run the program:bash
./triangulate
Используйте код с осторожностью.
3. Check result.txt for the output diagonals (0-based vertex indices):text
0, 2
Используйте код с осторожностью.

Algorithm Complexity

• Time Complexity: O(n²) — Initial ear status is computed for all n vertices in O(n²) (EarInit). Each of the n - 3 triangulation steps removes an ear in O(1) and updates the ear status of only its two adjacent neighbors in O(n).
• Space Complexity: O(n) — Stores vertices in a contiguous std::vector with linked-list pointers (prev/next) to avoid dynamic memory fragmentation.

References

• Joseph O'Rourke, Computational Geometry in C (2nd Edition), Chapter 1: Polygon Triangulation.
