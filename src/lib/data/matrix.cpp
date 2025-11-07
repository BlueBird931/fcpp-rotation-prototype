#include "matrix.hpp"
#include "triple.hpp"

matrix::matrix() : matrix(0, 0, 0.0)
{
}

matrix::matrix(unsigned rows, unsigned cols, double initial_value)
{
    m_rows = rows;
    m_cols = cols;

    m_matrix.resize(rows);
    for (unsigned i = 0; i < m_matrix.size(); i++)
    {
        m_matrix[i].resize(cols, initial_value);
    }
}

// Matrix Operations ------------------------------------------------------

matrix matrix::operator+(const matrix &B) const
{
    matrix sum(m_rows, m_cols, 0.0);
    unsigned i, j;
    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < m_cols; j++)
        {
            sum(i, j) = this->m_matrix[i][j] + B(i, j);
        }
    }
    return sum;
}

matrix matrix::operator-(const matrix &B) const
{
    matrix diff(m_rows, m_cols, 0.0);
    unsigned i, j;
    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < m_cols; j++)
        {
            diff(i, j) = this->m_matrix[i][j] - B(i, j);
        }
    }
    return diff;
}

matrix matrix::operator*(const matrix &B) const
{
    if (m_cols != B.getRows())
    {
        throw std::invalid_argument(
            "Second matrix rows don't match first matrix columns: A[" +
            std::to_string(m_rows) + ", " +
            std::to_string(m_cols) + "] * B[" +
            std::to_string(B.getRows()) + ", " +
            std::to_string(B.getCols()) + "]");
    }

    matrix multip(m_rows, B.getCols(), 0.0);
    unsigned i, j, k;
    double sum = 0.0;

    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < B.getCols(); j++)
        {
            sum = 0.0;
            for (k = 0; k < m_cols; k++)
            {
                sum += (*this)(i, k) * B(k, j);
            }
            multip(i, j) = sum;
        }
    }
    return multip;
}

triple matrix::operator*(const triple& t) const {
    if (m_cols != 3) {
        throw std::invalid_argument("Matrix must have 3 columns to multiply with triple");
    }
    if (m_rows != 3) {
        throw std::invalid_argument("Matrix must be 3x3 to return a triple result");
    }
    
    double result_x = m_matrix[0][0] * t(0) + m_matrix[0][1] * t(1) + m_matrix[0][2] * t(2);
    double result_y = m_matrix[1][0] * t(0) + m_matrix[1][1] * t(1) + m_matrix[1][2] * t(2);
    double result_z = m_matrix[2][0] * t(0) + m_matrix[2][1] * t(1) + m_matrix[2][2] * t(2);
    
    return triple(result_x, result_y, result_z);
}

matrix matrix::transpose()
{
    matrix transpose = matrix(m_cols, m_rows, 0.0);
    for (int i = 0; i < m_rows; i++)
    {
        for (int j = 0; j < m_cols; j++)
        {
            transpose(j, i) = m_matrix[i][j];
        }
    }
    return transpose;
}

matrix matrix::inverse()
{
    if (m_rows != m_cols)
    {
        throw std::invalid_argument("Matrix must be square to calculate the inverse.");
    }

    unsigned n = m_rows;
    matrix inverse = matrix(n, n * 2, 0.0);

    // augmente the matrix by the identity
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            inverse(i, j) = (*this)(i, j);
        }

        inverse(i, i + n) = 1;
    }

    for (int i = 0; i < n; i++)
    {
        double diag = inverse(i, i);

        if (diag == 0)
        {
            throw std::invalid_argument("Matrix is singular");
        }

        for (int j = 0; j < n * 2; j++)
        {
            inverse(i, j) /= diag;
        }

        for (int j = 0; j < n; j++)
        {
            if (j != i)
            {
                double factor = inverse(j, i);
                for (int k = 0; k < n * 2; k++)
                {
                    inverse(j, k) -= factor * inverse(i, k);
                }
            }
        }
    }

    matrix result = matrix(n, n, 0.0);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            result(i, j) = inverse(i, j + n);
        }
    }

    return result;
}

// Scalar Operations ------------------------------------------------------

matrix matrix::operator+(double scalar)
{
    matrix result(m_rows, m_cols, 0.0);
    unsigned i, j;
    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < m_cols; j++)
        {
            result(i, j) = this->m_matrix[i][j] + scalar;
        }
    }
    return result;
}

matrix matrix::operator-(double scalar)
{
    matrix result(m_rows, m_cols, 0.0);
    unsigned i, j;
    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < m_cols; j++)
        {
            result(i, j) = this->m_matrix[i][j] - scalar;
        }
    }
    return result;
}

matrix matrix::operator*(double scalar)
{
    matrix result(m_rows, m_cols, 0.0);
    unsigned i, j;
    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < m_cols; j++)
        {
            result(i, j) = this->m_matrix[i][j] * scalar;
        }
    }
    return result;
}

matrix matrix::operator/(double scalar)
{
    matrix result(m_rows, m_cols, 0.0);
    unsigned i, j;
    for (i = 0; i < m_rows; i++)
    {
        for (j = 0; j < m_cols; j++)
        {
            result(i, j) = this->m_matrix[i][j] / scalar;
        }
    }
    return result;
}

// Main Methods ------------------------------------------------------------

double &matrix::operator()(const unsigned &rowNo, const unsigned &colNo)
{
    if (rowNo >= m_rows || colNo >= m_cols)
    {
        throw std::invalid_argument("Matrix coordinates out of bounds");
    }
    return this->m_matrix[rowNo][colNo];
}

const double &matrix::operator()(const unsigned &rowNo, const unsigned &colNo) const
{
    if (rowNo >= m_rows || colNo >= m_cols)
    {
        throw std::invalid_argument("Matrix coordinates out of bounds");
    }
    return this->m_matrix[rowNo][colNo];
}

void matrix::print() const
{
    for (int i = 0; i < m_rows; i++)
    {
        for (int j = 0; j < m_cols; j++)
        {
            std::cout << m_matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "--------------------" << std::endl;
}

unsigned matrix::getRows() const
{
    return this->m_rows;
}

unsigned matrix::getCols() const
{
    return this->m_cols;
}

std::ostream &operator<<(std::ostream &os, const matrix &mat)
{
    for (unsigned i = 0; i < mat.m_rows; i++)
    {
        for (unsigned j = 0; j < mat.m_cols; j++)
        {
            os << mat.m_matrix[i][j] << " ";
        }
        os << std::endl;
    }
    return os;
}