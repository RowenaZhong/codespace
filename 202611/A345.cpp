#include <bits/stdc++.h>
using namespace std;
int N, S, T, E;
const int MAXT = 101;
int f[MAXT][MAXT], Ans[MAXT][MAXT], tmp[MAXT][MAXT];
map<int, int> discrete;

void Init()
{
    memset(Ans, 0x37, sizeof(Ans));
    for (int i = 0; i < MAXT; i++)
        Ans[i][i] = 0;
}

void Mul1()
{
    for (int i = 1; i < MAXT; i++)
        for (int j = 1; j < MAXT; j++)
            tmp[i][j] = Ans[i][j];
    for (int i = 1; i < MAXT; i++)
        for (int j = 1; j < MAXT; j++)
            Ans[i][j] = 0x37373737;
    for (int i = 1; i < MAXT; i++)
        for (int j = 1; j < MAXT; j++)
            for (int k = 1; k < MAXT; k++)
                Ans[i][j] = min(Ans[i][j], tmp[i][k] + f[k][j]);
}

void Mul2()
{
    for (int i = 1; i < MAXT; i++)
        for (int j = 1; j < MAXT; j++)
            tmp[i][j] = f[i][j];
    for (int i = 1; i < MAXT; i++)
        for (int j = 1; j < MAXT; j++)
            f[i][j] = 0x37373737;
    for (int i = 1; i < MAXT; i++)
        for (int j = 1; j < MAXT; j++)
            for (int k = 1; k < MAXT; k++)
                f[i][j] = min(f[i][j], tmp[i][k] + tmp[k][j]);
}

void Power()
{
    while (N)
    {
        if (N & 1)
            Mul1(); // Ans = Ans * f
        Mul2();     // f = f * f
        N >>= 1;
    }
}

int main()
{
    scanf("%d %d %d %d", &N, &T, &S, &E);
    memset(f, 0x37, sizeof(f));
    for (int i = 1; i <= T; i++)
    {
        int u, v, w;
        scanf("%d %d %d", &w, &u, &v);
        if (!discrete.count(u))
            discrete[u] = discrete.size() + 1;
        if (!discrete.count(v))
            discrete[v] = discrete.size() + 1;
        u = discrete[u];
        v = discrete[v];
        f[u][v] = f[v][u] = min(w, f[u][v]);
    }
    Init();
    Power();
    S = discrete[S];
    E = discrete[E];
    printf("%d\n", Ans[S][E]);
    return 0;
}