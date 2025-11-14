// matrix operations
// 11-13-2025

#include <iostream>  // for input/output
#include <fstream>   // for file handling
#include <iomanip>   // for setw()
#include <vector>    // std::vector
using namespace std;  // avoid std:: for standard functions


// matrix class
class Matrix {
private:
    int size;       // stores N, size of NxN matrix
    vector<vector<int>> data;   // 2D vector to store matrix values

public:
    // initializes size N matrix filled with zeroes
    Matrix(int n = 0) : size(n), data(n, vector<int>(n, 0)) {}

    // return matrix size
    int getSize() const { return size; }

    // read N×N matrix from file
    void read(ifstream &file) {
        for (int i = 0; i < size; i++)      // loop through rows
            for (int j = 0; j < size; j++)  // loop through columns
                file >> data[i][j];         // reads each value
    }

    // prints matrix
    void print(const string &label = "Matrix") const {
        cout << label << " (" << size << "x" << size << "):\n";  // displays label and size
        for (int i = 0; i < size; i++) {     // loop through rows
            for (int j = 0; j < size; j++)   // loop through columns
                cout << setw(5) << data[i][j];  // print each number aligned
            cout << "\n";  // new line after each row
        }
        cout << "\n";   // new line after matrix
    }

    // operator overload for matrix addition
    Matrix operator+(const Matrix &other) const {
        Matrix result(size);   // create result matrix
        for (int i = 0; i < size; i++)   // loop through each row
            for (int j = 0; j < size; j++)   // loop through each column
                result.data[i][j] = data[i][j] + other.data[i][j];   // add elements
        return result;   // return matrix
    }

    // operator overload for matrix multiplication
    Matrix operator*(const Matrix &other) const { 
        Matrix result(size);    // create result matrix
        for (int i = 0; i < size; i++)   // loop through each row of A
            for (int j = 0; j < size; j++)   // loop through each column of B
                for (int k = 0; k < size; k++)   // loop for multiplication sum
                    result.data[i][j] += data[i][k] * other.data[k][j];   // product
        return result;   // return matrix
    }

    // diagonal sums
    void diagonalSums() const {
        int mainDiag = 0, secDiag = 0;   // sum of main, secondary diagonal
        for (int i = 0; i < size; i++) {   // loop through diagonal positions
            mainDiag += data[i][i];    // main diagonal element
            secDiag += data[i][size - 1 - i];   // secondary diagonal element
        }
        // print results
        cout << "main diagonal sum: " << mainDiag << "\n";
        cout << "secondary diagonal sum: " << secDiag << "\n\n";
    }

    // swap rows
    static Matrix swapRows(Matrix mat, int r1 = 0, int r2 = 1) {
        swap(mat.data[r1], mat.data[r2]); // swap row r1 and r2
        return mat;  // return modified copy
    }

    // swap columns
    static Matrix swapCols(Matrix mat, int c1 = 0, int c2 = 1) {
        for (int i = 0; i < mat.size; i++)   // loop through rows
            swap(mat.data[i][c1], mat.data[i][c2]);  // swap column elements
        return mat;   // return modified copy
    }

    // update element
    static Matrix update(Matrix mat, int r = 0, int c = 0, int val = 100) {
        mat.data[r][c] = val;   // set matrix[r][c] = val
        return mat;  // return modified copy
    }
};

// main
int main() {
    string filename;   // store filename input
    cout << "enter filename: ";   /// ask user for file name
    cin >> filename;

    ifstream file(filename);   // try to open file
    if (!file) {   // if failed
        cerr << "error: Cannot open file.\n";  // error message
        return 1;   // exit program
    }

    int N;  // store matrix size
    file >> N;   // read first integer in file

    Matrix A(N), B(N);  // create two NxN matrcices
    A.read(file);   // read matrix A from file
    B.read(file);   // read matrix B from file

    cout << "original matrices:\n";
    A.print("matrix A");
    B.print("matrix B");

    cout << "addition:\n";
    (A + B).print("A + B");

    cout << "multiplication:\n";
    (A * B).print("A * B");

    cout << "diagonal sums:\n";
    A.diagonalSums();

    Matrix::swapRows(A, 0, 1).print("row swapped");

    Matrix::swapCols(A, 0, 1).print("column swapped");

    Matrix::update(A, 0, 0, 100).print("epdated matrix");

    return 0;  // end
}
