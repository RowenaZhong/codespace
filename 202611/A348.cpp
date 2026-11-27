#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1007;
const double eps = 1e-5, MAXL = 10000005;

struct City
{
    int x, y, z;
} cities[MAXN];
int N;

bool vis[MAXN];
double l[MAXN][MAXN];
double dis[MAXN];

void init()
{
    for (int i = 1; i <= N; i++)
        for (int j = 1; j < i; j++)
            l[i][j] = l[j][i] = hypot(cities[i].x - cities[j].x, cities[i].y - cities[j].y);
}

double CalcW(int u, int v, double expected_k)
{
    int c = cities[u].z - cities[v].z;
    if (c < 0)
        c = -c;
    double _l = l[u][v];
    return c - _l * expected_k;
}

double Prim(double expected_k)
{
    memset(vis, 0x00, sizeof(vis));
    int cnt = 0;
    double sum = 0;
    for (int i = 1; i <= N; i++)
        dis[i] = MAXL;
    dis[1] = 0;
    for (int k = 1; k <= N; k++)
    {
        int u = 0;
        for (int i = 1; i <= N; i++)
            if (!vis[i] && (!u || dis[i] < dis[u]))
                u = i;
        vis[u] = true;
        sum += dis[u];
        for (int i = 1; i <= N; i++)
            if (!vis[i] && CalcW(u, i, expected_k) < dis[i])
                dis[i] = CalcW(u, i, expected_k);
    }
    return sum;
}

int main()
{
kel:
    scanf("%d", &N);
    if (N == 0)
        return 0;
    for (int i = 1; i <= N; i++)
        scanf("%d %d %d", &cities[i].x, &cities[i].y, &cities[i].z);

    init();

    double l = 0, r = MAXL;
    while (r - l > eps)
    {
        double mid = (l + r) / 2, ans = Prim(mid);
        if (ans < 0)
            r = mid;
        else
            l = mid;
        // printf("%.3lf\t%.3lf\n", mid, ans);
    }
    printf("%.3lf\n", l);
    goto kel;
}