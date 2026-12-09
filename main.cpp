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

class EssayPaper : public Paper {
    int awarded, violations;

public:
    EssayPaper(int a, int v)
        : Paper("Essay", 50, 0.25), awarded(a), violations(v) {}

    double score() const override {
        return clamp(awarded - 2.0 * violations);
    }
};

class Candidate {
    string name;
    int roll;
    Paper* papers[3];
    int paperCount;
    double finalScore;
    int rank;

public:
    Candidate() : name(""), roll(0), paperCount(0), finalScore(0), rank(0) {
        for (int i = 0; i < 3; i++) papers[i] = nullptr;
    }

    ~Candidate() {
        for (int i = 0; i < paperCount; i++) delete papers[i];
    }

    Candidate(const Candidate&) = delete;
    Candidate& operator=(const Candidate&) = delete;

    void setDetails(const string& n, int r) {
        name = n;
        roll = r;
    }

    bool addPaper(Paper* p) {
        if (paperCount >= 3) {
            delete p;
            return false;
        }
        papers[paperCount++] = p;
        return true;
    }
    void computeFinal() {
        double weighted = 0, totalWeight = 0;
        for (int i = 0; i < paperCount; i++) {
            weighted += papers[i]->score() / papers[i]->getMaxMarks() * 100.0
                        * papers[i]->getWeightage();
            totalWeight += papers[i]->getWeightage();
        }
        finalScore = (totalWeight > 0) ? weighted / totalWeight : 0;
    }

    void setRank(int r) { rank = r; }
    int getRank() const { return rank; }
    double getFinalScore() const { return finalScore; }
    string getName() const { return name; }
    int getRoll() const { return roll; }
};

int main() {
    Paper* papers[3];
    papers[0] = new ObjectivePaper(20, 4);
    papers[1] = new NumericalPaper(10, 3);
    papers[2] = new EssayPaper(38, 1);

    for (int i = 0; i < 3; i++) {
        cout << papers[i]->getTitle() << ": " << papers[i]->score()
             << "/" << papers[i]->getMaxMarks() << endl;
    }

    for (int i = 0; i < 3; i++) {
        delete papers[i];
    }
    return 0;
}