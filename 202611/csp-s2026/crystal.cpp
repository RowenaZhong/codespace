#include <bits/stdc++.h>
using namespace std;
int n;

long long m;
const int MAXN = 5e5 + 7;

long long a[MAXN], pre[MAXN];

int main()
{
    freopen("crystal.in", "r", stdin);
    freopen("crystal.out", "w", stdout);
    scanf("%d %lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", a + i);
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++)
        pre[i] = pre[i - 1] + a[i];
    int ans = 1;
    for (int i = 2; i <= n; i++)
    {
        int l = 1, r = i;
        while (l < r)
        {
            auto mid = (l + r + 1) >> 1;
            if (mid * a[i] - pre[i] + pre[i - mid] <= m)
                l = mid;
            else
                r = mid - 1;
        }
        ans = max(ans, r);
    }
    printf("%d\n", ans);
    return 0;
}