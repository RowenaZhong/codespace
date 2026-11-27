#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2e6 + 7;
int n;
long long d, x[MAXN];
int cnt[MAXN], sum_cnt[MAXN];

inline void solve()
{
    scanf("%d %lld", &n, &d);
    for (int i = 1; i <= n; i++)
        scanf("%lld", x + i);
    long long Ans = 0;
    for (int i = 1; i <= n; i++)
    {
        int last_step_l = i, last_step_r = i;
        sum_cnt[i - 1] = 0, sum_cnt[i] = 1;
        for (int j = i + 1; j <= n; j++)
        {
            if (x[j] - x[last_step_r] > d)
            {
                if (x[j] - x[j - 1] > d)
                    goto kel;
                last_step_l = last_step_r + 1;
                last_step_r = j - 1;
            }
            while (x[j] - x[last_step_l] > d)
                last_step_l++;
            cnt[j] = sum_cnt[last_step_r] - sum_cnt[last_step_l - 1];
            sum_cnt[j] = cnt[j] + sum_cnt[j - 1];
            if (cnt[j] == 2)
                Ans++;
        }
    kel:;
    }
    printf("%lld\n", Ans);
}
int main()
{
    int c, t;
    scanf("%d %d", &c, &t);
    while (t--)
        solve();
    return 0;
}