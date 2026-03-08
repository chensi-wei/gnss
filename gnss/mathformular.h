#pragma once
#include<cmath>
#include<vector>
#include<Eigen/Eigen>
using namespace Eigen;





template <class T>
//简单拉格朗日八阶差值
T SimpleLagrangeInterpolation(const std::vector<T>& X, const std::vector<T>& Y,
    const T x) noexcept(false)
{
    if (Y.size() < X.size()) {//！=？
        cout << "Input vectors must be of same size";
    }
    size_t i, j;
    T Yx(0);
    for (i = 0; i < X.size(); i++) {
        if (x == X[i]) return Y[i];

        T Li(1);
        for (j = 0; j < X.size(); j++)
            if (i != j)  Li *= (x - X[j]) / (X[i] - X[j]);

        Yx += Li * Y[i];
    }
    return Yx;//x时刻对应的位置
}



template<typename T>
//plus
void LagrangeInterpolation(const std::vector<T>& X, const std::vector<T>& Y,
    const T& x, T& y, T& dydx)
{
    if (Y.size() < X.size() || X.size() < 4) {
        cout << "Input vectors must be of same length, at least 4";
    }

    std::size_t i, j, k, N = X.size(), M;
    M = (N * (N + 1)) / 2;
    std::vector<T> P(N, T(1)), Q(M, T(1)), D(N, T(1));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i != j) {
                P[i] *= x - X[j];
                D[i] *= X[i] - X[j];
                if (i < j) {
                    for (k = 0; k < N; k++) {
                        if (k == i || k == j) continue;
                        Q[i + (j * (j + 1)) / 2] *= (x - X[k]);
                    }
                }
            }
        }
    }
    y = dydx = T(0);
    for (i = 0; i < N; i++) {
        y += Y[i] * (P[i] / D[i]);
        T S(0);
        for (k = 0; k < N; k++) if (i != k) {
            if (k < i) S += Q[k + (i * (i + 1)) / 2] / D[i];
            else    S += Q[i + (k * (k + 1)) / 2] / D[i];
        }
        dydx += Y[i] * S;
    }
}