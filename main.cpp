#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

using Matrix = vector<vector<int>>;

class MatrixGenerator {
public:
    int size;

    MatrixGenerator(int size) : size(size) {}

    Matrix generateMatrix() {
        Matrix m(size, vector<int>(size));
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                m[i][j] = rand() % 10;
        return m;
    }
};

class SingleThreadMultiplier {
    const Matrix& matrixA;
    const Matrix& matrixB;
    Matrix result;
    int size;

public:
    SingleThreadMultiplier(const Matrix& a, const Matrix& b)
        : matrixA(a), matrixB(b), size(a.size()),
        result(a.size(), vector<int>(a.size(), 0)) {
    }

    void multiply() {
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                for (int k = 0; k < size; ++k)
                    result[i][j] += matrixA[i][k] * matrixB[k][j];
    }

    const Matrix& getResult() const { return result; }
};

class MultiThreadMultiplier {
    const Matrix& matrixA;
    const Matrix& matrixB;
    Matrix result;
    int numThreads;
    int size;

public:
    MultiThreadMultiplier(const Matrix& a, const Matrix& b, int numThreads)
        : matrixA(a), matrixB(b), numThreads(numThreads), size(a.size()),
        result(a.size(), vector<int>(a.size(), 0)) {
    }

    void multiplyPart(int startRow, int endRow) {
        for (int i = startRow; i < endRow; ++i)
            for (int j = 0; j < size; ++j)
                for (int k = 0; k < size; ++k)
                    result[i][j] += matrixA[i][k] * matrixB[k][j];
    }

    void multiply() {
        vector<thread> threads;
        int rowsPerThread = size / numThreads;
        int remainder = size % numThreads;

        int startRow = 0;
        for (int t = 0; t < numThreads; ++t) {
            int endRow = startRow + rowsPerThread + (t < remainder ? 1 : 0);
            threads.emplace_back(&MultiThreadMultiplier::multiplyPart, this, startRow, endRow);
            startRow = endRow;
        }

        for (auto& th : threads)
            th.join();
    }

    const Matrix& getResult() const { return result; }
};

class ResultValidator {
public:
    bool compareMatrices(const Matrix& A, const Matrix& B) {
        if (A.size() != B.size()) return false;

        for (size_t i = 0; i < A.size(); ++i)
            for (size_t j = 0; j < A[i].size(); ++j)
                if (A[i][j] != B[i][j]) return false;

        return true;
    }
};

class PerformanceAnalyzer {
    const Matrix& matrixA;
    const Matrix& matrixB;

public:
    PerformanceAnalyzer(const Matrix& a, const Matrix& b)
        : matrixA(a), matrixB(b) {
    }

    double measureSingleThread(Matrix& outResult) {
        SingleThreadMultiplier stm(matrixA, matrixB);

        auto start = chrono::high_resolution_clock::now();
        stm.multiply();
        auto end = chrono::high_resolution_clock::now();

        outResult = stm.getResult();

        return chrono::duration<double, milli>(end - start).count();
    }

    double measureMultiThread(int numThreads, Matrix& outResult) {
        MultiThreadMultiplier mtm(matrixA, matrixB, numThreads);

        auto start = chrono::high_resolution_clock::now();
        mtm.multiply();
        auto end = chrono::high_resolution_clock::now();

        outResult = mtm.getResult();

        return chrono::duration<double, milli>(end - start).count();
    }

    double calculateSpeedup(double singleTime, double multiTime) {
        return singleTime / multiTime;
    }

    double calculateEfficiency(double speedup, int numThreads) {
        return speedup / numThreads;
    }
};

class ReportGenerator {
    int matrixSize;
    double singleTime;
    double multiTime;
    int numThreads;
    double speedup;
    double efficiency;
    bool resultsMatch;

public:
    ReportGenerator(int matrixSize, double singleTime, double multiTime,
        int numThreads, double speedup, double efficiency, bool resultsMatch)
        : matrixSize(matrixSize), singleTime(singleTime), multiTime(multiTime),
        numThreads(numThreads), speedup(speedup), efficiency(efficiency),
        resultsMatch(resultsMatch) {
    }

    void displayResults() {
        cout << "\n========================================\n";
        cout << "   Multithreading Performance Report\n";
        cout << "========================================\n";
        cout << fixed << setprecision(4);
        cout << "  Matrix Size      : " << matrixSize << " x " << matrixSize << "\n";
        cout << "  Threads Used     : " << numThreads << "\n";
        cout << "----------------------------------------\n";
        cout << "  Single-Thread    : " << setw(10) << singleTime << " ms\n";
        cout << "  Multi-Thread     : " << setw(10) << multiTime << " ms\n";
        cout << "----------------------------------------\n";
        cout << "  Speedup          : " << setw(10) << speedup << "x\n";
        cout << "  Efficiency       : " << setw(9) << efficiency * 100.0 << " %\n";
        cout << "----------------------------------------\n";
        cout << "  Results Match    : " << (resultsMatch ? "YES (correct)" : "NO (error!)") << "\n";
        cout << "========================================\n\n";
    }
};

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    const int MATRIX_SIZE = 512;
    const int NUM_THREADS = static_cast<int>(thread::hardware_concurrency());

    cout << "Computer Organization Project\n";
    cout << "Multithreaded Matrix Multiplication Performance Analysis\n";
    cout << "Students: Ali Elhelisy 220303928, Mazen Mohamed 220303940\n";
    cout << "\nDetected hardware threads: " << NUM_THREADS << "\n";
    cout << "Generating " << MATRIX_SIZE << "x" << MATRIX_SIZE << " matrices...\n";

    MatrixGenerator gen(MATRIX_SIZE);
    Matrix A = gen.generateMatrix();
    Matrix B = gen.generateMatrix();

    PerformanceAnalyzer analyzer(A, B);
    ResultValidator validator;

    Matrix singleResult, multiResult;

    cout << "Running single-threaded multiplication...\n";
    double singleTime = analyzer.measureSingleThread(singleResult);

    cout << "Running multi-threaded multiplication (" << NUM_THREADS << " threads)...\n";
    double multiTime = analyzer.measureMultiThread(NUM_THREADS, multiResult);

    bool match = validator.compareMatrices(singleResult, multiResult);
    double speedup = analyzer.calculateSpeedup(singleTime, multiTime);
    double efficiency = analyzer.calculateEfficiency(speedup, NUM_THREADS);

    ReportGenerator report(MATRIX_SIZE, singleTime, multiTime,
        NUM_THREADS, speedup, efficiency, match);
    report.displayResults();

    cout << "Thread Count Sweep (matrix size = " << MATRIX_SIZE << ")\n";
    cout << left
        << setw(12) << "Threads"
        << setw(16) << "Time (ms)"
        << setw(12) << "Speedup"
        << setw(12) << "Efficiency"
        << "\n";

    cout << string(52, '-') << "\n";
    cout << setw(12) << 1
        << setw(16) << singleTime
        << setw(12) << "1.0000"
        << setw(12) << "100.00 %"
        << "\n";

    for (int t = 2; t <= NUM_THREADS; ++t) {
        Matrix tempResult;
        double t_time = analyzer.measureMultiThread(t, tempResult);
        double t_speedup = analyzer.calculateSpeedup(singleTime, t_time);
        double t_efficiency = analyzer.calculateEfficiency(t_speedup, t);

        cout << fixed << setprecision(4);
        cout << setw(12) << t
            << setw(16) << t_time
            << setw(12) << t_speedup
            << setw(11) << t_efficiency * 100.0 << " %"
            << "\n";
    }

    cout << string(52, '-') << "\n";

    return 0;
}
