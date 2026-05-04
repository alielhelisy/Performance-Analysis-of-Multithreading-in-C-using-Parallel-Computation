# Performance Analysis of Multithreading in C++ using Parallel Computation

This project compares single-threaded and multi-threaded matrix multiplication in C++. It was created for a Computer Organization course project to measure how parallel computation affects execution time, speedup, and efficiency.

## Project Overview

The program generates two random square matrices and multiplies them using two approaches:

- Single-threaded multiplication, where one thread computes the full result matrix.
- Multi-threaded multiplication, where matrix rows are divided across multiple CPU threads.

After both methods run, the program validates that the results match and prints a performance report. It also performs a thread-count sweep from 1 thread up to the number of hardware threads detected on the machine.

## Features

- Random matrix generation
- Single-threaded matrix multiplication
- Multi-threaded matrix multiplication using `std::thread`
- Automatic detection of available hardware threads
- Result validation between single-threaded and multi-threaded outputs
- Timing with `std::chrono::high_resolution_clock`
- Speedup and efficiency calculation
- Thread-count performance table

## Technologies Used

- C++17
- Visual Studio 2022
- Standard C++ Library
- `std::thread`
- `std::chrono`

## Project Structure

```text
220303928_ELHELISY/
├── 220303928_ELHELISY.sln      # Visual Studio solution
├── 220303928_ELHELISY.vcxproj  # Visual Studio C++ project file
├── main.cpp                    # Main source code
├── README.md                   # Project documentation
└── .gitignore                  # Git ignore rules
```

## How It Works

1. The program creates two random `512 x 512` matrices.
2. It multiplies them once using a single thread.
3. It multiplies them again using all available hardware threads.
4. It compares both result matrices to confirm correctness.
5. It prints execution time, speedup, and efficiency.
6. It repeats the multi-threaded test for different thread counts.

## Build and Run

### Using Visual Studio

1. Open `220303928_ELHELISY.sln` in Visual Studio 2022.
2. Select `x64` as the platform.
3. Choose either `Debug` or `Release` configuration.
4. Build the solution.
5. Run the project from Visual Studio.

### Using Developer Command Prompt

From the project folder, run:

```bat
msbuild 220303928_ELHELISY.sln /p:Configuration=Release /p:Platform=x64
```

Then run the generated executable from the build output folder.

## Sample Output

```text
Computer Organization Project
Multithreaded Matrix Multiplication Performance Analysis
Detected hardware threads: 16
Generating 512x512 matrices...
Running single-threaded multiplication...
Running multi-threaded multiplication (16 threads)...

========================================
   Multithreading Performance Report
========================================
  Matrix Size      : 512 x 512
  Threads Used     : 16
  Single-Thread    :   ... ms
  Multi-Thread     :   ... ms
  Speedup          :   ...x
  Efficiency       :   ... %
  Results Match    : YES (correct)
========================================
```

Actual timing values depend on the CPU, system load, compiler configuration, and whether the program is built in Debug or Release mode.

## Performance Metrics

- **Speedup**: `single-thread time / multi-thread time`
- **Efficiency**: `speedup / number of threads`

Higher speedup means the multi-threaded version ran faster. Higher efficiency means the available threads were used more effectively.

## Notes

For more accurate performance measurements, run the project in `Release` mode instead of `Debug` mode.

## Authors

- Ali Elhelisy - 220303928
- Mazen Mohamed - 220303940
