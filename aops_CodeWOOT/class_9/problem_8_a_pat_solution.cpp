#include<iostream>
#include<vector>
#include<utility>
#include<random>
#include<cmath>
#include<iomanip>
#include<set>
using namespace std;

mt19937 gen(13.0);
double sqrt3 = sqrt(3.0);
bool check(vector<pair<double, double> > *points, vector<pair<double, double> > *centers) {
    int num_points = points->size();
    int num_centers = centers->size();
    if (num_centers > num_points) {
      return false;
    }
    set<int> points_covered;
    for (auto &c: *centers) {
        double cx = c.first;
        double cy = c.second;
        for (int i = 0; i < num_points; ++i) {
            double px = points->at(i).first;
            double py = points->at(i).second;
            double dx = cx-px;
            double dy = cy-py;
            double dist = sqrt(dx*dx + dy*dy);
            if (dist <= 0.500000001) {
            points_covered.insert(i);
            }
        }
    }
    if ((int)(points_covered.size()) < num_points) {
        return false;
    }
    for (int i = 0; i < num_centers; ++i) {
        double cx1 = centers->at(i).first;
        double cy1 = centers->at(i).second;    
        for (int j = i + 1; j < num_centers; ++j) {
            double cx2 = centers->at(j).first;
            double cy2 = centers->at(j).second;
            double dx = cx2-cx1;
            double dy = cy2-cy1;
            double dist = sqrt(dx*dx + dy*dy);
            if (dist <= 0.999999999) {
                return false;
            }
        }
    }
    return true;
}
int main() {
    int G;
    cin >> G;
    vector<pair<double, double>> holes(G);
    for (int i = 0; i < G; i++) {
        cin >> holes[i].first >> holes[i].second;
    }
    cout << "POSSIBLE" << '\n';
    bool works = false;
    vector<pair<double, double>> centers;
    uniform_real_distribution<double> disx(0.0, 1.0);
    uniform_real_distribution<double> disy(0.0, sqrt3);
    while (!works) {
        double a = disx(gen);
        double b = disy(gen);
        bool curr = true;
        set<pair<double, double>> used;
        for (int i = 0; i < G; i++) {
            double x = holes[i].first;
            double y = holes[i].second;
            double d = ((y - b) * 2)/sqrt3;
            double c = x - d/2 - a;
            d = round(d);
            c = round(c);
            double new_x = c + d/2 + a;
            double new_y = (sqrt3 * d)/2 + b;
            if ((new_x - x) * (new_x - x) + (new_y - y) * (new_y - y) >= 0.25) {
                curr = false;
                break;
            }
            used.insert({new_x, new_y});
        }
        if (curr) {
            for (pair<double, double> center : used) {
                centers.push_back(center);
            }
            if (check(&holes, &centers)) {
                works = true;
            }
            else {
                centers.clear();
            }
        }
    }
    cerr << centers.size() << '\n';
    for (pair<double, double> center : centers) {
        cerr << fixed << setprecision(9) << center.first << ' ' << center.second << '\n';
    }
    return 0;
}
