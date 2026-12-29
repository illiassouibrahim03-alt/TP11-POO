
#include "../include/matrice.hpp"

#include <iomanip>
#include <ostream>
#include <stdexcept>

Matrice::Matrice(std::size_t lignes, std::size_t colonnes,
                 double valeur)
    : lignes_{lignes},
      colonnes_{colonnes},
      valeurs_(lignes * colonnes, valeur)
{
}

Matrice::Matrice(
    std::initializer_list<std::initializer_list<double>> lignes)
    : lignes_{lignes.size()},
      colonnes_{lignes.size() == 0 ? 0 : lignes.begin()->size()}
{
    valeurs_.reserve(lignes_ * colonnes_);

    for (const auto& ligne : lignes) {
        if (ligne.size() != colonnes_) {
            throw std::invalid_argument(
                "Toutes les lignes doivent avoir la meme longueur");
        }

        valeurs_.insert(valeurs_.end(),
                        ligne.begin(), ligne.end());
    }
}

void Matrice::verifierMemesDimensions(const Matrice& autre) const
{
    if (lignes_ != autre.lignes_ ||
        colonnes_ != autre.colonnes_) {
        throw std::invalid_argument(
            "Dimensions des matrices incompatibles");
    }
}

Matrice& Matrice::operator+=(const Matrice& autre)
{
    verifierMemesDimensions(autre);

    for (std::size_t k = 0; k < valeurs_.size(); ++k) {
        valeurs_[k] += autre.valeurs_[k];
    }

    return *this;
}

Matrice& Matrice::operator-=(const Matrice& autre)
{
    verifierMemesDimensions(autre);

    for (std::size_t k = 0; k < valeurs_.size(); ++k) {
        valeurs_[k] -= autre.valeurs_[k];
    }

    return *this;
}

Matrice& Matrice::operator*=(double k)
{
    for (double& v : valeurs_) {
        v *= k;
    }

    return *this;
}

Matrice operator*(const Matrice& a, const Matrice& b)
{
    if (a.colonnes_ != b.lignes_) {
        throw std::invalid_argument(
            "Dimensions incompatibles pour le produit matriciel");
    }

    Matrice resultat(a.lignes_, b.colonnes_);

    for (std::size_t i = 0; i < a.lignes_; ++i) {
        for (std::size_t j = 0; j < b.colonnes_; ++j) {
            double somme = 0.0;

            for (std::size_t k = 0; k < a.colonnes_; ++k) {
                somme += a(i, k) * b(k, j);
            }

            resultat(i, j) = somme;
        }
    }

    return resultat;
}

Matrice Matrice::transposee() const
{
    Matrice t(colonnes_, lignes_);

    for (std::size_t i = 0; i < lignes_; ++i) {
        for (std::size_t j = 0; j < colonnes_; ++j) {
            t(j, i) = (*this)(i, j);
        }
    }

    return t;
}

std::ostream& operator<<(std::ostream& flux, const Matrice& m)
{
    for (std::size_t i = 0; i < m.lignes_; ++i) {
        for (std::size_t j = 0; j < m.colonnes_; ++j) {
            flux << std::fixed << std::setprecision(2)
                 << std::setw(8) << m(i, j);
        }

        flux << '\n';
    }

    return flux;
}
