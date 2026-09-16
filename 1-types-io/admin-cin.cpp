// File: admin-cin.cpp

#include <cmath>
#include <format>
#include <iostream>
#include <string>

int main() {
  std::string first_name{};
  std::string last_name{};

  char gender{};

  int birth_year{};
  int birth_month{};
  int birth_day{};
  std::string weekday{};

  int c_score{};
  int music_score{};
  int medicine_score{};

  std::cin >> first_name >> last_name >> gender;
  std::cin >> birth_year >> birth_month >> birth_day;
  std::cin >> weekday;

  std::cin >> c_score >> music_score >> medicine_score;

  double mean{(c_score + music_score + medicine_score) / 3.0};
  double sd{std::sqrt((std::pow(c_score - mean, 2) +
      std::pow(music_score - mean, 2) +
      std::pow(medicine_score - mean, 2)) / 3.0)};

  std::cout << std::format("{}\t{}\t{}\n", first_name, last_name, gender);
  std::cout << std::format("{}-{}-{}\t{:.3}.\n", birth_month, birth_day, birth_year, weekday);
  std::cout << std::format("{}\t{}\t{}\n", c_score, music_score, medicine_score);
  std::cout << std::format("{:.1f}\t{:.2f}\n", mean, sd);

  return 0;
}
