# RandViz

RandViz is a C++ repository dedicated to implementing and demonstrating various randomized algorithms and probabilistic data structures. This project serves as a collection of robust and efficient implementations of fundamental randomized data structures like Skip Lists and Treaps, along with probabilistic structures such as Bloom Filters. It includes a demonstration framework to showcase their functionalities and performance characteristics.

## Key Features & Benefits

*   **Diverse Randomized Data Structures:** Includes well-implemented versions of classic randomized data structures like Skip Lists and Treaps.
*   **Probabilistic Data Structures:** Features an efficient implementation of the Bloom Filter.
*   **Modular Design:** Each data structure and algorithm is encapsulated within its own header (`.hpp`) and source (`.cpp`) files, promoting reusability and maintainability.
*   **Demonstration Framework:** A dedicated `demo` module allows users to quickly see the data structures in action, understand their usage, and observe their behavior.
*   **High Performance:** Written in C++ for optimal performance, leveraging modern C++ features.
*   **Educational Resource:** Provides clear examples and structured code for learning and understanding randomized algorithms.

## Prerequisites & Dependencies

To build and run RandViz, you will need:

*   **C++ Compiler:** A C++11 compatible compiler (e.g., GCC, Clang, MSVC).
*   **Make Utility:** The `make` build automation tool.
*   **Standard C++ Library:** No external third-party libraries are explicitly required beyond the standard C++ library.

## Installation & Setup Instructions

Follow these steps to get RandViz up and running on your local machine:

1.  **Clone the Repository:**
    Start by cloning the RandViz repository to your local machine using Git:
    ```bash
    git clone https://github.com/midnight1211/RandViz.git
    cd RandViz
    ```

2.  **Build the Project:**
    Navigate into the cloned directory and use `make` to compile the project. The `Makefile` at the root handles the compilation of all source files and links them to create the demo executable.
    ```bash
    make
    ```
    This command will compile all components and create the necessary object files and potentially an executable (e.g., `bin/randviz_demo` or `randviz_demo` in the root, depending on the Makefile's target).

3.  **Run Demos (Optional):**
    After successful compilation, you can run the demonstration program to see the data structures in action. The exact executable name and location might vary based on the `Makefile`, but it's typically located in a `bin/` directory or the project root.
    ```bash
    # Example: If the executable is named 'randviz_demo' in a 'bin' directory
    ./bin/randviz_demo

    # Example: If the executable is named 'demos' in the root directory
    ./demos
    ```
    Refer to your `Makefile` for the exact output executable name and path if the above examples do not work.

## Usage Examples & API Documentation

The `demo/demos.cpp` file serves as a comprehensive example of how to use the various data structures implemented in RandViz. Below is a simplified example illustrating how to integrate and use a `SkipList` in your own C++ project.

First, ensure your project can include the necessary header files (e.g., by adding the `algorithms/` and `ds/` directories to your include path).

```cpp
// main.cpp
#include <iostream>
#include "algorithms/skiplist.hpp"
#include "ds/bloomfilter.hpp" // Example for Bloom Filter

int main() {
    // --- Example: Using SkipList ---
    std::cout << "--- SkipList Demo ---" << std::endl;
    SkipList<int> skipList;

    std::cout << "Inserting elements: 10, 20, 5, 15, 25" << std::endl;
    skipList.insert(10);
    skipList.insert(20);
    skipList.insert(5);
    skipList.insert(15);
    skipList.insert(25);

    std::cout << "Searching for 15: " << (skipList.search(15) ? "Found" : "Not Found") << std::endl;
    std::cout << "Searching for 30: " << (skipList.search(30) ? "Found" : "Not Found") << std::endl;

    std::cout << "Deleting 15" << std::endl;
    skipList.remove(15);
    std::cout << "Searching for 15 after deletion: " << (skipList.search(15) ? "Found" : "Not Found") << std::endl;

    // --- Example: Using BloomFilter ---
    std::cout << "\n--- BloomFilter Demo ---" << std::endl;
    BloomFilter<std::string> bf(100, 3); // 100 bits, 3 hash functions

    bf.add("apple");
    bf.add("banana");
    bf.add("cherry");

    std::cout << "Contains 'apple': " << (bf.contains("apple") ? "Possibly" : "No") << std::endl;
    std::cout << "Contains 'grape': " << (bf.contains("grape") ? "Possibly" : "No") << std::endl;
    std::cout << "Contains 'banana': " << (bf.contains("banana") ? "Possibly" : "No") << std::endl;

    return 0;
}
```

Compile and link your `main.cpp` with the RandViz object files (e.g., `skiplist.o`, `bloomfilter.o`, etc.) to create your executable. The `Makefile` provided in this repository can serve as a reference for compilation flags and linking steps.

For more detailed API usage, refer to the respective header files (`.hpp`) for class definitions, methods, and comments.

## Configuration Options

Configuration for RandViz primarily involves modifying the `Makefile`. You can adjust:

*   **Compiler Flags (`CXXFLAGS`):** Modify optimization levels (e.g., `-O2`, `-O3`), debugging symbols (`-g`), warnings (`-Wall`, `-Wextra`), or C++ standard (`-std=c++11`, `-std=c++14`, etc.).
*   **Compiler (`CXX`):** Change the C++ compiler being used (e.g., `g++`, `clang++`).
*   **Output Directories:** Adjust where compiled object files (`.o`) or the final executable are placed.

Example `Makefile` modifications:

```makefile
# Change C++ standard to C++17
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

# Use Clang instead of GCC
CXX := clang++
```

There are no specific runtime configuration files or environment variables for this project as of now. All options are compile-time configurable via the `Makefile`.

## Contributing Guidelines

We welcome contributions to RandViz! If you'd like to contribute, please follow these guidelines:

1.  **Fork the Repository:** Start by forking the `RandViz` repository to your GitHub account.
2.  **Create a Branch:** Create a new branch for your feature or bug fix:
    ```bash
    git checkout -b feature/your-feature-name
    ```
    or
    ```bash
    git checkout -b bugfix/issue-description
    ```
3.  **Make Changes:** Implement your changes, ensuring they adhere to the existing code style.
    *   Add new algorithms or data structures.
    *   Improve existing implementations (e.g., performance, error handling).
    *   Extend the demonstration capabilities.
    *   Fix bugs.
4.  **Test Your Changes:** Ensure your code compiles without warnings and passes any relevant tests (or add new tests if applicable in the `demo/` directory).
5.  **Commit Your Changes:** Write clear and concise commit messages.
    ```bash
    git commit -m "feat: Add new feature X"
    ```
6.  **Push to Your Fork:** Push your branch to your forked repository on GitHub.
    ```bash
    git push origin feature/your-feature-name
    ```
7.  **Create a Pull Request:** Open a pull request from your branch to the `main` branch of the original `RandViz` repository. Provide a detailed description of your changes.

## License Information

This project currently does not have a specified license.

For open-source projects, it is highly recommended to choose a license to define the terms under which the software can be used, modified, and distributed. Popular choices include:

*   **MIT License:** Permissive, allowing almost unrestricted use.
*   **Apache License 2.0:** Permissive, with patent grants.
*   **GPLv3:** Copyleft license, requiring derived works to also be open source.

Please consider adding a `LICENSE` file to the repository.

## Acknowledgments

*   Thanks to all potential contributors who help improve this project.
*   Inspiration for algorithms and data structures often comes from classic computer science textbooks and online resources.
