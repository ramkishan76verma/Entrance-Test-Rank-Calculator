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

int main(){
  cout<<"Entrance Test Rank Calculator"<<endl;
  return 0;
}