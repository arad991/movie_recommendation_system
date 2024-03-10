#include "RecommendationSystem.h"
#include <algorithm>

RecommendationSystem::RecommendationSystem (){}


bool smart_ptr_cmpr_func::operator() (const sp_movie &lhs
, const sp_movie &rhs) const
{
  return *lhs < *rhs;
}

sp_movie RecommendationSystem::add_movie (const std::string &name, int year,
                                          const std::vector<double> &features)
{
  sp_movie movie = std::make_shared<Movie> (name, year);
  rs_db[movie] = features;
  return movie;
}

sp_movie RecommendationSystem::recommend_by_content (const User& user)
{
  //stage 1
  double avg = 0;
  double counter = 0;
  for (const auto &tuple: user.get_ranks ())
  {
    avg += tuple.second;
    counter++;
  }
  avg = avg / counter;
  std::map<sp_movie, double> avg_map;
  for (auto &tuple
      : user.get_ranks ())
  {
    avg_map[tuple.first] = tuple.second;

  }
  // stage 2
  int i = 0;
  std::vector<std::vector<double>> pref_arr;
  for (auto &tuple
      : avg_map)
  {
    tuple.second -= avg;
    auto vec_prf = \
    multiply_vector_in_scalar (rs_db[tuple.first], tuple.second);
    pref_arr.insert (pref_arr.begin () + i, vec_prf);
    i++;
  }
  // stage 3
  std::vector<double> normalized_vec = summarize_vectors (pref_arr);
  rank_map ranks_map = user.get_ranks ();
  sp_movie movie_to_recommend = nullptr;
  double max = (double) -1 * INFINITY;
  for (const auto &tuple: rs_db)
  {
    if (ranks_map.find (tuple.first) == ranks_map.end ())
    {
      auto not_recommended_vec = rs_db[tuple.first];
      double similar = multiply_vectors\
 (normalized_vec, not_recommended_vec) / (calculate_norm (normalized_vec)
                                          * calculate_norm (not_recommended_vec));
      if (max < similar)
      {
        max = similar;
        movie_to_recommend = tuple.first;
      }
    }
  }
  return movie_to_recommend;
}

double RecommendationSystem::predict_movie_score
    (const User &user, const sp_movie &movie, int k)
{
  rank_map ranks_map = user.get_ranks ();
  auto unranked_vector = rs_db[movie];
  double unranked_norm = calculate_norm (unranked_vector);
  std::map<sp_movie, double> similarity_map;
  std::vector<sp_movie> similarity_vector;
  std::vector<double> similarity_vector_double;
  double numerator = 0;
  double denominator = 0;
  for (const auto &ranked_movie: ranks_map)
  {
    auto ranked_vec = rs_db[ranked_movie.first];
    double similarity = multiply_vectors
                            (ranked_vec, unranked_vector)
                        / calculate_norm (ranked_vec)
                        * unranked_norm;
    similarity_vector.push_back (ranked_movie.first);
    similarity_vector_double.push_back (similarity);
  }
  for (int i = 0; i < k; i++)
  {
    auto maximum = std::max_element
        (similarity_vector_double.begin (), similarity_vector_double.end ());
    int index = (int) std::distance (similarity_vector_double.begin (),
                                    maximum);
    similarity_map[similarity_vector[index]] = *maximum;
    // removing the max element from the vector
    similarity_vector.erase (similarity_vector.begin () + index);
    similarity_vector_double.erase (similarity_vector_double.begin () + index);
  }
  for (const auto &tuple: similarity_map)
  {
    numerator += (ranks_map[tuple.first] * tuple.second);
    denominator += tuple.second;
  }
  return (numerator / denominator);
}

sp_movie RecommendationSystem::get_movie(const std::string &name,
                                         int year) const
{
  sp_movie movie = std::make_shared<Movie> (name, year);
  auto found = rs_db.find (movie);
  if (found == rs_db.end ())
  {
    // if the movie is not found, return nullptr
    return nullptr;
  }
  return found->first;
}

sp_movie RecommendationSystem::recommend_by_cf(const User &user_rankings,
                                               int k)
{
  rank_map ranks_map = user_rankings.get_ranks ();
  sp_movie movie_to_recommend = nullptr;
  std::map<sp_movie, double> predictions_map;
  for (const auto &tup: rs_db)
  {
    if (ranks_map.find (tup.first) == ranks_map.end ())
    {
      predictions_map[tup.first] = predict_movie_score (
          user_rankings, tup.first, k);
    }
    // set max the -infinity for the first time, so we can compare it
    double max = (double) -1 * INFINITY;
    for (auto &pre: predictions_map)
    {
      if (pre.second > max)
      {
        max = pre.second;
        movie_to_recommend = pre.first;
      }
    }
  }
  return movie_to_recommend;
}

std::ostream &operator<<(std::ostream &os, const RecommendationSystem &rs)
{
  for(const auto& tuple : rs.rs_db) {
    sp_movie movie = tuple.first;
    os << *movie ;
  }
  return os;
}