

// don't change those includes
#include "User.h"
#include "RecommendationSystem.h"

// implement your cpp code here

User::User (const std::string &userName, const rank_map &rank_map,
            std::shared_ptr<RecommendationSystem> &rs)
{
    this->userName = userName;
    this->rankMap = rank_map;
    this->rs = rs;

}

std::string User::get_name() const {
  return userName;
}

void User::add_movie_to_rs(const std::string &name, int year,
                     const std::vector<double> &features,
                     double rate) {
  sp_movie current_movie = rs->add_movie (name,year,features);
  rankMap[current_movie] = rate;
}

sp_movie User::get_recommendation_by_content () const
{
  return rs->recommend_by_content (*this);
}

double User::get_prediction_score_for_movie(const std::string& name,
                                            int year, int k) const
{
  auto movie = std::make_unique<Movie>(name , year);
  return rs->predict_movie_score (*this,
                                          std::move(movie), k);
}

sp_movie User::get_recommendation_by_cf (int k) const
{
  return rs->recommend_by_cf (*this, k);
}

rank_map User::get_ranks () const
{
  return rankMap;
}

std::ostream &operator<< (std::ostream &os, const User &user)
{
  os << "name: " << user.get_name() << std::endl;
  os << *user.rs << std::endl;
  return os;
}