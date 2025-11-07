#include "triple.hpp"

triple::triple() : matrix(1, 3, 0.0) {
}

triple::triple(double x, double y, double z) : matrix(1, 3, 0.0)
{
    (*this)(0) = x;
    (*this)(1) = y;
    (*this)(2) = z;
}

triple::triple(double val) : matrix(1, 3, val) {}

double triple::dot(triple& other) {
    return (*this)(0) * other(0) +
           (*this)(1) * other(1) +
           (*this)(2) * other(2);
}

triple triple::cross(triple &other) const {
    return triple(
        (*this)(1) * other(2) - (*this)(2) * other(1),
        (*this)(2) * other(0) - (*this)(0) * other(2),
        (*this)(0) * other(1) - (*this)(1) * other(0));
}

double& triple::operator()(const unsigned &col) {
    if(col >= 3) {
        throw std::invalid_argument("Triple coordinates out of bounds"); 
    }
    
    return matrix::operator()(0, col);
}

const double& triple::operator()(const unsigned &col) const{
    if(col >= 3) {
        throw std::invalid_argument("Triple coordinates out of bounds"); 
    }
    
    return matrix::operator()(0, col);
}

triple& triple::operator=(const matrix& other) {
        matrix::operator=(other);
        return *this;
}

triple triple::operator*(const matrix& other) {
    matrix temp = matrix::operator*(other);
    triple result;
    for (int i = 0; i < 3; ++i) {
        result(i) = temp(0, i);
    }
    return result;
}

triple triple::operator*(const double scalar) {
    triple result(0.0, 0.0, 0.0);
    for (int i = 0; i < 3; ++i) {
        result(i) = (*this)(i) * scalar;
    }
    return result;
}