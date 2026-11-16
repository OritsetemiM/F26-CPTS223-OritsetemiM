# F26-CPTS223-OritsetemiM
PA2

-Explain why insertion, lookup, and erase in your avl_map run in logarithmic time,
and how AVL rebalancing keeps them that way.

insertion, lookup, and erase in my avl_map run in logarithmic time because the tree is always height balanced. When looking for a node, since the height is always big O log n, finding a node is going to have a big O of log n. Insertion and erase also big O log n because they both still go from the root to the bottom (or whatever node is being deleted for erase), which is still the height of the tree. Rotations take constant time so it will still big log n. Balancing keeps it this way because it keeps it from being a singly linked list which is linear time which is way worse


-Compare your avl_map benchmark results with std::map, and discuss the trade-offs.

Avl found 1000 ZIP codes in 579292 nanoseconds
Std::map found 1000 ZIP codes in 724083 nanoseconds
Avl erased 1000 ZIP codes in 990166 nanoseconds
Std::map erased 1000 ZIP codes in 890209 nanoseconds

My Avl tree ran faster in lookups while the std::map ran faster in erases. The good thing about avltrees is that you can ensure it is balanced and has a height of log n however it takes a while to code and implement. This is a benefit for using a std::map even though it has a slower lookup. I would defenitly perfer to use a std::map because the avl tree took me a while to code though am glad I got the experience.


# PA3 Amazon Query Engine

A command-line REPL (Read-Eval-Print Loop) for querying the Amazon product data in `amazon_products.csv`.

## Starter files

| File | Purpose |
| --- | --- |
| `main.cpp` | REPL skeleton: reads commands and splits them into a command word and an argument |
| `csv_parser.h`, `csv_parser.cpp` | `ParseCsvLine`, which splits one CSV line into its fields |
| `tests.cpp` | `cassert` test functions; add tests for your container(s) here |
| `amazon_products.csv` | Product data (10,002 products, 10 columns); do not edit it |
| `Makefile` | Build, run, and test targets |

## Building and running the starter code

| Command | What it does |
| --- | --- |
| `make` | Builds `mainexe` (the REPL) and `testexe` (the tests) |
| `make run` | Builds if needed, then starts the REPL |
| `make test` | Builds if needed, then runs the tests |
| `make clean` | Removes the built programs |

The Makefile compiles every `.cpp` file in this folder (not in subfolders), so new `.cpp` and `.h` files placed here are picked up without editing it.

The program opens `amazon_products.csv` by name, so run it from this folder. If you start it from a debugger, set the debugger's working directory to this folder too.

## Notes on the data

- Categories are separated by `|` with no surrounding spaces, e.g. `Toys & Games|Puzzles|Jigsaw Puzzles`.
- Products with no category information have the category `NA`.
- Other columns can be empty. Brand Name and List Price are empty in every row.

<!-- Replace everything above with your own README. It must cover the three sections below. -->

## How to build and run
1. navigate to PA3 folder
2. make clean
3. make
4. if no errors, make run
5. to test make test

## Data structure choice
I decided to use an AVL tree due to it always having an insert and find of log n due to the balance. For most of the data structures we have looked at (at least since I've written this), have a possibility of being n time complexity for its worst case. The balancing of a avl tree keeping its height logarithmic makes sure i wont ever have n time complexity. The time complexity for find is log n and for list inventory klogn depending on how many products are in the category


## Data decisions
I reprensented blank values by using NA so the missing product information is clearly shown to the user as not available. I would store the products original category string into the product class though used a function to split the string into seperate categories and put it into a vector of strings for each category of a product.




## PA 4

1.
to build the program:
1. make clean
2. make 
3. make test will test everything continue if terminal says all tests passed
4. make run if make didn't return any errors, this will run the program

2.
for my city class I only holds the city name, its country, its population, and the latitude of the location. Adding all of the categories is really unneccessary because we are just sorting based of these 4. For my quick sort pivot i decided to choose the middle. This is because the population is already sorted, if i choose the highest of lowest index, it will be the worst possible case. The middle would be the best. The other categories are random so it wouldn't do much. I didn't change anything from the intial template. It helps just in case we want to sort in increasing or decreasing order. 

3.
The first test case, testCorrectness checks whether each of the sorts actually work for each of the categories. After each sort I check if the supposed order is the order of the vector. For testEdgeCases, I check an empty vector, a single-element vector, already sorted input, reverse sorted input, and input where every element is equal for each of the sorting algorithms. For testGenerality, I check if my sorting algorithms actually work with different data types not just cities.

4.
popuation: QS: 48.4402 ms SS: 27.7293 ms
city: QS: 148.395 ms SS: 143.282 ms
latitude: QS: 104.172 ms SS: 66.7131 ms

5.
i expect quicksort to be faster for population because its already sorted and i would expect nlogn to be better than the average n^3/2 time of shell sort. For city and latitude I would expect both of them to be close maybe spliting each category for each sort. After looking at the stats, I was actually really surprised. I didn't expect shell sort to be as dominate to quick sort. Maybe this is because of the way the elements are positioned for the city and latitude, though population is still a surprise to me.