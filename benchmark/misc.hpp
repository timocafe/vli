#ifndef VLI_MAIN_MISC_HPP
#define VLI_MAIN_MISC_HPP

#include <gmpxx.h>

#include <boost/static_assert.hpp>

#include "vli/integer.hpp"
#include "vli/polynomial.hpp"
#include "vli/vector.hpp"
namespace vli {
template <typename Polynomial>
struct polynomial_multiply_type_gmp {};

template <typename Coeff, int Order, class Var0, class Var1, class Var2, class Var3>
struct polynomial_multiply_type_gmp<
    polynomial<Coeff, max_order_each<Order>, Var0, Var1, Var2, Var3>> {
  typedef polynomial<mpz_class, max_order_each<Order>, Var0, Var1, Var2, Var3> type;
  typedef polynomial<mpz_class, max_order_each<2 * Order>, Var0, Var1, Var2, Var3> type_res;
};

template <typename Coeff, int Order, class Var0, class Var1, class Var2, class Var3>
struct polynomial_multiply_type_gmp<
    polynomial<Coeff, max_order_combined<Order>, Var0, Var1, Var2, Var3>> {
  typedef polynomial<mpz_class, max_order_combined<Order>, Var0, Var1, Var2, Var3> type;
  typedef polynomial<mpz_class, max_order_combined<2 * Order>, Var0, Var1, Var2, Var3> type_res;
};
}  // namespace vli

namespace tools {
template <typename Polynomial>
void converter(typename vli::vector<Polynomial>& v_vli,
               vli::vector<typename vli::polynomial_multiply_type_gmp<Polynomial>::type>& v_gmp) {
  typedef typename vli::polynomial_multiply_type_gmp<Polynomial>::type Polynomial_gmp;
  typename Polynomial::iterator it_poly_vli;
  typename Polynomial_gmp::iterator it_poly_gmp;

  std::size_t vec_size = v_vli.size();

  for (int i = 0; i < vec_size; ++i) {
    it_poly_vli = v_vli[i].begin();
    it_poly_gmp = v_gmp[i].begin();
    for (; it_poly_vli != v_vli[i].end(); ++it_poly_vli, ++it_poly_gmp) {
      (*it_poly_gmp) = vli::detail::gmp_convert_helper<mpz_class>::apply(*it_poly_vli);
    }
  }
}

template <typename Polynomial>
mpz_class normalize_fixed_width(mpz_class value) {
  typedef typename vli::polynomial_multiply_result_type<Polynomial>::type Result;
  typedef typename Result::value_type Coeff;
  mpz_class modulus(1);
  modulus <<= Coeff::numwords * sizeof(typename Coeff::value_type) * 8;
  value %= modulus;
  if (value < 0) value += modulus;
  return value;
}

template <typename Polynomial>
bool equal(typename vli::polynomial_multiply_result_type<Polynomial>::type& p_vli,
           typename vli::polynomial_multiply_type_gmp<Polynomial>::type_res& p_gmp) {
  typedef typename vli::polynomial_multiply_type_gmp<Polynomial>::type Polynomial_gmp;
  typedef typename vli::polynomial_multiply_type_gmp<Polynomial>::type_res Polynomial_gmp_res;

  typename vli::polynomial_multiply_result_type<Polynomial>::type::iterator it_poly_vli =
      p_vli.begin();
  typename vli::polynomial_multiply_type_gmp<Polynomial>::type_res::iterator it_poly_gmp =
      p_gmp.begin();

  for (; it_poly_vli != p_vli.end(); ++it_poly_vli, ++it_poly_gmp) {
    mpz_class converted = vli::detail::gmp_convert_helper<mpz_class>::apply(*it_poly_vli);
    if (normalize_fixed_width<Polynomial>(*it_poly_gmp) !=
        normalize_fixed_width<Polynomial>(converted))
      return false;
  }

  return true;
}

}  // namespace tools
#endif  // VLI_MAIN_MISC_HPP
