// -*- lsst-c++ -*-

#ifndef __SESSION_HPP_
#define __SESSION_HPP_

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

#define N_DATA_SAVE 2

class Session {
private:
  std::string m_filename = "";

  long m_bestScore = 0;
  long m_coins = 0;

  Session(std::string filename);
  Session(std::vector<std::string> &stringVect);

public:
  static Session fromFile(std::string filename);
  static Session temp();

  void updateBestScore(long score);
  void addCoin(long amount);

  long getBestScore();
  long getCoins();

  void save();
};

#endif