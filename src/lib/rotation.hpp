#include "./data/matrix.hpp"
#include "./data/triple.hpp"
#include "./common/quaternion.hpp"

class rotation {
    public:
        struct RigidBody
        {
            /* Costanti */
            double mass; // massa del corpo M
            matrix Ibody; // tensore di inerzia in body space
            matrix IbodyInv;

            /* Variabili di stato */
            triple x; // posizione x(t)
            fcpp::quaternion q; // orientamento q(t)
            triple P; // momento lineare P(t)
            triple L; // momento angolare L(t)

            /* Variabili ausiliare */
            matrix Iinv; // tensore di inerzia inverso I(t)^-1
            matrix R; // matrice di rotazione
            triple v; // velocità lineare
            triple omega; // velocità angolare

            /* Quantità calcolate */
            triple F; // forza applicata
            triple t; // torque, coppia di forze
        };

        
};