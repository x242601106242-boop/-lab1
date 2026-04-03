#include <iostream>
#include <vector>
#include <ctime> 

using namespace std;

// 平凡算法单路累加
double sum1(const vector<double>& data) {
    double res = 0;
    for (size_t i = 0; i < data.size(); i++) {
        res += data[i];
    }
    return res;
}

// 优化算法二路链式累加
double sum2(const vector<double>& data) {
    double s1 = 0, s2 = 0;
    size_t size = data.size();
    for (size_t i = 0; i < size; i += 2) {
        s1 += data[i];
        if (i + 1 < size) s2 += data[i + 1];
    }
    return s1 + s2;
}

int main() {
    const int N = 10000000; // 测试一千万个数据
    vector<double> data(N, 1.1);

    // 测试平凡算法
    clock_t start = clock();
    double res1 = sum1(data);
    clock_t end = clock();
    cout << "平凡算法: 求和结果： " << res1 << " 用时: " << (double)(end - start) << "ms" << endl;

    // 测试优化算法
    start = clock();
    double res2 = sum2(data);
    end = clock();
    cout << "优化算法: 求和结果： " << res2 << " 用时: " << (double)(end - start) << "ms" << endl;

    return 0;
}