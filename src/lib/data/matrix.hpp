#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <sstream>
#include <string>
#include <vector>
#include <tuple>
#include <cmath>

#ifndef FCPP_DATA_MATRIX_H_
#define FCPP_DATA_MATRIX_H_

class triple;

class matrix {
    private:
        unsigned m_rows;
        unsigned m_cols;
        std::vector<std::vector<double>> m_matrix;

    public:
        matrix();
        matrix(unsigned, unsigned, double);

        // Matrix Operations
        matrix operator+(const matrix &) const;
        matrix operator-(const matrix &) const;
        matrix operator*(const matrix &) const;
        triple operator*(const triple& t) const;

        
        matrix transpose();
        matrix inverse();

        // Scalar Operations
        matrix operator+(double);
        matrix operator-(double);
        matrix operator*(double);
        matrix operator/(double);

        // Main methods
        double& operator()(const unsigned &, const unsigned &);
        const double& operator()(const unsigned &, const unsigned &) const;
        
        void print() const;
        unsigned getRows() const;
        unsigned getCols() const;

        // Other
        friend std::ostream& operator<<(std::ostream& os, const matrix& mat);
};

#endif // FCPP_DATA_MATRIX_H_