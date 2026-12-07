#include <iostream>
using namespace std;

class Paper {

protected:
  const int maxMarks;
  const double weightage;
  string title;

    double clamp(double s) const {
        if (s < 0) return 0;
        if (s > maxMarks) return maxMarks;
        return s;
    }

public:
  Paper(const string& t,int maxM, double w):
    maxMarks(maxM), weightage(w), title(t) {}

  virtual ~Paper() {}
  
  virtual double score() const = 0;

  int getMaxMarks() const {return maxMarks;}
  double getWeightage() const {return weightage;}
  string getTitle() const {return title;}
};

class ObjectivePaper : public Paper {
    int correct, wrong;

public:
    ObjectivePaper(int c, int w)
        : Paper("Objective", 100, 0.40), correct(c), wrong(w) {}

    double score() const override {
        return clamp(4.0 * correct - 1.0 * wrong);
    }
};

class NumericalPaper : public Paper {
    int correct, wrong;

public:
    NumericalPaper(int c, int w)
        : Paper("Numerical", 60, 0.35), correct(c), wrong(w) {}

    double score() const override {
        return clamp(4.0 * correct - 2.0 * wrong);
    }
};

int main(){
  cout<<"Entrance Test Rank Calculator"<<endl;
  return 0;
}