#include "./data/matrix.hpp"
#include "./data/triple.hpp"
#include "./common/quaternion.hpp"

class body
{   
    private:
        /* Costants */
        double mass;        // body mass M
        matrix Ibody;       // inertia tensor in body space
        matrix IbodyInv;

        /* State variables */
        // triple x;        // position x(t)
        fcpp::quaternion q; // orientation q(t)
        // triple P;        // linear momentum P(t)
        triple L;           // angular momentum L(t)

        /* Variabili ausiliare */
        matrix Iinv;        // inverse world space inertia tensor I(t)^-1
        matrix R;           // orientation in matrix form 
        // triple v;        // linear velocity
        triple omega;       // angular velocoty
        // triple F;        // force applied
        triple torque; 
        
        /**
         * @brief converts a quaternion to a rotation matrix
         * @param q quaternion to convert
         */
        matrix quaternion_to_matrix(const fcpp::quaternion& q) const {
            double r = q[0], i = q[1], j = q[2], k = q[3];
            
            matrix result = matrix(3, 3, 0.0);
            result(0,0) = 1 - 2*j*j - 2*k*k;  result(0,1) = 2*i*j - 2*r*k;      result(0,2) = 2*i*k + 2*r*j;
            result(1,0) = 2*i*j + 2*r*k;      result(1,1) = 1 - 2*i*i - 2*k*k;  result(1,2) = 2*j*k - 2*r*i;
            result(2,0) = 2*i*k - 2*r*j;      result(2,1) = 2*j*k + 2*r*i;      result(2,2) = 1 - 2*i*i - 2*j*j;
            
            return result;
        }

    public:
        /**
         * @brief Main constructor
         */
        body(double m, matrix I) :
            mass(m),
            Ibody(I),
            IbodyInv(Ibody.inverse()),
            q(1.0, 0.0, 0.0, 0.0),
            Iinv(3, 3, 0.0),
            R(3, 3, 0.0),
            L(0.0, 0.0, 0.0),
            omega(0.0, 0.0, 0.0),
            torque(0.0, 0.0, 0.0)
        {
            R(0,0) = 1.0;
            R(1,1) = 1.0;
            R(2,2) = 1.0;
        }

        void integrate(double& dt) {
            // update angular momentum
            L = L + torque * dt;    

            // update_auxiliary_variables
            R = quaternion_to_matrix(q);
            Iinv = R * IbodyInv * R.transpose();
            omega = Iinv * L;

            // compute derivatives
            fcpp::quaternion q_omega = fcpp::quaternion(0, omega(0), omega(1), omega(2));
            fcpp::quaternion q_dot = 0.5 * (q_omega * q);

            //update state variables
            q = q + q_dot * dt;
            q = q / fcpp::norm(q);
        }

        /**
         * @brief applies a force specified by a vector on a point in the body's local space
         */
        void apply_force_at_point(triple& force, triple& point_body_space) {
            triple point_world = point_body_space * R;
            torque = torque + point_world.cross(force);
        }

        /**
         * @brief resets the torque to 0
         */
        void clear_forces() {
            torque = triple(0, 0, 0);
        }

        friend std::ostream& operator<<(std::ostream& os, const body& b) {
            os << b.q << std::endl;

            return os;
        }

};