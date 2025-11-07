#include "matrix.hpp"


#ifndef FCPP_DATA_TRIPLE_H_
#define FCPP_DATA_TRIPLE_H_

class triple : public matrix {
    public:
        triple();
        triple(double, double, double);
        triple(double);

        // Dot product (scalar product)
        double dot(triple&);

        // Cross product (vector product)
        triple cross(triple&) const;

        double& operator()(const unsigned &);
        const double& operator()(const unsigned &) const;

        triple& operator=(const matrix& other);

        triple operator*(const double scalar);
        triple operator*(const matrix& other);
        
};

#endif // FCPP_DATA_TRIPLE_H_