#pragma once
#include <ctime>
#include <iostream>

class TimerTool
{
public :
  TimerTool(std::string execute_name)
  {
    execute_name_ = execute_name;
    start = clock();
    end = clock();
  }

  ~TimerTool()
  {
    end = clock();
    double total_time = (double)(end - start) / CLOCKS_PER_SEC;
    std::cout << execute_name_ << " total use time  is ----" << total_time << "s" << std::endl;
  }
private:
  clock_t start;
  clock_t  end;
  std::string execute_name_ = "";
};

