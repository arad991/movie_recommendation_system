
#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H
#include "User.h"
#include <map>
#include <cmath>

struct smart_ptr_cmpr_func {
    bool operator()(const sp_movie & lhs , const sp_movie &  rhs ) const;
};

typedef  std::map<sp_movie,std::vector<double> , smart_ptr_cmpr_func > db_map;

class RecommendationSystem
{
 private:
  db_map rs_db;
  /**
   * Multiply two vectors element by element and sum the result
   * @param vec1 first vector
   * @param vec2 second vector
   * @return the result of the multiplication
   */
  double multiply_vectors\
  (const std::vector<double>& vec1, const std::vector<double>& vec2) {
    // if the vectors have different sizes, return 0
    if (vec1.size() != vec2.size())
    {
      return 0.0;
    }
    double res = 0.0;

    // Multiply corresponding elements and sum the result
    for (size_t i = 0; i < vec1.size(); ++i) {
      res += vec1[i] * vec2[i];
    }
    return res;
  }

  /**
   * Calculate the norm of a vector
   * @param vec the vector
   * @return the norm of the vector
   */
  double calculate_norm(const std::vector<double>& vec) {
    double norm_sqrt = 0.0;

    for (const auto& element : vec) {
      norm_sqrt += element * element;
    }

    double norm = std::sqrt(norm_sqrt);
    return norm;
  }
  std::vector<double> multiply_vector_in_scalar\
  (const std::vector<double>& vec, double scalar)
  {
    std::vector<double> result;
    result.reserve(vec.size());

    for (const auto& element : vec)
    {
      result.push_back(element * scalar);
    }

    return result;
  }

  /**
   * Sum a vector of vectors
   * @param vectors the vector of vectors
   * @return the sum of the vectors
   */
  std::vector<double> summarize_vectors\
  (const std::vector<std::vector<double>>& vectors) {
    if (vectors.empty()) {
      return {};
    }

    std::vector<double> sum = vectors[0];

    for (size_t i = 1; i < vectors.size(); ++i) {
      const std::vector<double>& curr_vector = vectors[i];

      // if the vectors have different sizes, return an empty vector
      if (curr_vector.size() != sum.size()) {
        return {};
      }
      for (size_t j = 0; j < sum.size(); ++j) {
        sum[j] += curr_vector[j];
      }
    }
    return sum;
  }
public:

	explicit RecommendationSystem();
    /**
     * adds a new movie to the system
     * @param name name of movie
     * @param year year it was made
     * @param features features for movie
     * @return shared pointer for movie in system
     */
	sp_movie add_movie(const std::string& name,int year,
                       const std::vector<double>& features);


    /**
     * a function that calculates the movie with
     * highest score based on movie features
     * @param ranks user ranking to use for algorithm
     * @return shared pointer to movie in system
     */
	sp_movie recommend_by_content(const User& user);

    /**
     * a function that calculates the
     * movie with highest predicted score based on ranking of other movies
     * @param ranks user ranking to use for algorithm
     * @param k
     * @return shared pointer to movie in system
     */
	sp_movie recommend_by_cf(const User& user, int k);


    /**
     * Predict a user rating for a movie given argument
     * using item cf procedure with k most similar movies.
     * @param user_rankings: ranking to use
     * @param movie: movie to predict
     * @param k:
     * @return score based on algorithm as described in pdf
     */
	double predict_movie_score(const User &user, const sp_movie &movie,
												  int k);

	/**
	 * gets a shared pointer to movie in system
	 * @param name name of movie
	 * @param year year movie was made
	 * @return shared pointer to movie in system
	 */
	sp_movie get_movie(const std::string &name, int year) const;


    friend std::ostream &operator<<(std::ostream &os,
        const RecommendationSystem &system);

};


#endif //RECOMMENDATIONSYSTEM_H
