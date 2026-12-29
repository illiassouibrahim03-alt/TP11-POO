
#include "../include/matrice.hpp"

#include <iostream>

int main()
{
    // Notes des 4 etudiants dans 3 UE
    const Matrice notes{
        {12.0, 15.0, 9.0},
        {14.0, 11.0, 16.0},
        {8.0, 10.0, 12.0},
        {17.0, 13.5, 15.0}
    };

    // Coefficients des UE
    const Matrice coefficients{
        {4.0},
        {3.0},
        {2.0}
    };

    constexpr double sommeCoefficients = 4.0 + 3.0 + 2.0;

    // Calcul des moyennes ponderees
    const Matrice moyennes =
        (notes * coefficients) * (1.0 / sommeCoefficients);

    std::cout << "====================================\n";
    std::cout << "       TP11 - CLASSE MATRICE\n";
    std::cout << "====================================\n\n";

    std::cout << "Notes des etudiants :\n";
    std::cout << notes << '\n';

    std::cout << "Coefficients des UE :\n";
    std::cout << coefficients << '\n';

    std::cout << "Moyennes ponderees :\n";
    std::cout << moyennes << '\n';

    // Test de l'addition
    Matrice A{{1, 2}, {3, 4}};
    Matrice B{{5, 6}, {7, 8}};

    std::cout << "Addition A + B :\n";
    std::cout << A + B << '\n';

    // Test de la soustraction
    std::cout << "Soustraction A - B :\n";
    std::cout << A - B << '\n';

    // Test de la multiplication par un scalaire
    std::cout << "Multiplication A * 2 :\n";
    std::cout << A * 2.0 << '\n';

    // Test de la transposee
    std::cout << "Transposee de A :\n";
    std::cout << A.transposee() << '\n';

    // Test de l'egalite
    std::cout << "A == A : " << (A == A) << '\n';

    return 0;
}
