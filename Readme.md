Project Overview

This project implements a Greedy Maximum-Overlap algorithm to reconstruct the shortest possible text from a collection of overlapping text fragments.

The objective is to combine fragments by identifying the maximum overlap between pairs and merging them to produce a shorter reconstructed string.

Algorithm Used

Greedy Maximum-Overlap Heuristic

The algorithm repeatedly:

Reads the input text fragments.

Identifies and removes duplicate fragments.

Removes fragments that are completely contained within another fragment.

Calculates the overlap between pairs of remaining fragments.

Selects the pair with the maximum overlap.

Merges the selected fragments.

Repeats the process until no further merges are possible.

Technologies

Programming Language: C

Algorithm Design: Greedy Algorithm

Problem Domain: String Processing and Text Reconstruction

Complexity Analysis: Big O Notation

Algorithm Design

The greedy strategy selects the pair of fragments with the largest available overlap at each iteration.

For example:

Input fragments:

ABCDE

DEFGH

GHIJK

Reconstruction:

ABCDE + DEFGH = ABCDEFGH

ABCDEFGH + GHIJK = ABCDEFGHIJK

Final reconstructed text:

ABCDEFGHIJK

Complexity Analysis

The algorithm evaluates possible overlaps between fragments and repeatedly merges the best available pair.

The overall time complexity depends on the number of fragments, their lengths, and the implementation of overlap detection and merging.

The greedy heuristic is not guaranteed to produce the globally optimal shortest superstring.

Correctness and Limitations

Selects maximum available overlap at each iteration.

Preserves the original fragment content.

Eliminates redundant fragments through preprocessing.

Produces a valid reconstructed superstring.

Does not guarantee a globally optimal solution.

Testing

Testing should cover:

Fragments with complete overlaps.

Fragments with partial overlaps.

Fragments without overlaps.

Duplicate fragments.

Fragments contained within other fragments.

Single-fragment input.

Empty or invalid input.

Conclusion

This project demonstrates how a greedy algorithm can solve a practical text reconstruction problem using maximum-overlap selection. It also illustrates the trade-off between computational efficiency and guaranteed optimality.

Author 
Rizwan Mohammed 