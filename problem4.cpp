#include <cstdio>

const int maxn = 3000;
const int maxe = 80000;
const int infc = 1000000;

int nz, mr, sz, dc, hh, tn;
int src, snk;
int resi[205];
int head[maxn], lvl[maxn], cur[maxn], que[maxn];
int eto[maxe], ecap[maxe], enx[maxe];
int ec = 0, qt = 0;
int ru[1005], rv[1005], rc[1005], rt[1005], rk[1005];
int cz[105], ccap[105];

void inithd(int i)
{
    if (i >= maxn)
        return;
    head[i] = -1;
    inithd(i + 1);
}

void inilv(int i)
{
    if (i >= maxn)
        return;
    lvl[i] = -1;
    inilv(i + 1);
}

void copyc(int i)
{
    if (i >= maxn)
        return;
    cur[i] = head[i];
    copyc(i + 1);
}

int nid(int z, int t)
{
    return (z - 1) * (hh + 1) + t;
}

void adde(int u, int v, int c)
{
    eto[ec] = v;
    ecap[ec] = c;
    enx[ec] = head[u];
    head[u] = ec;
    ec = ec + 1;
    eto[ec] = u;
    ecap[ec] = 0;
    enx[ec] = head[v];
    head[v] = ec;
    ec = ec + 1;
}

void readr(int i)
{
    if (i == nz + 1)
        return;
    scanf("%d", &resi[i]);
    readr(i + 1);
}

void storrd(int i)
{
    if (i == mr)
        return;
    scanf("%d %d %d %d %d", &ru[i], &rv[i], &rc[i], &rt[i], &rk[i]);
    storrd(i + 1);
}

void storct(int i)
{
    if (i == dc)
        return;
    scanf("%d %d", &cz[i], &ccap[i]);
    storct(i + 1);
}

void addwt(int z, int t)
{
    if (t >= hh)
        return;
    adde(nid(z, t), nid(z, t + 1), infc);
    addwt(z, t + 1);
}

void waitz(int z)
{
    if (z > nz)
        return;
    addwt(z, 0);
    waitz(z + 1);
}

void addsr(int z)
{
    if (z > nz)
        return;
    if (resi[z] > 0)
        adde(src, nid(z, 0), resi[z]);
    addsr(z + 1);
}

void addrd(int u, int v, int c, int tt, int k, int t)
{
    if (t >= k || t + tt > hh)
        return;
    adde(nid(u, t), nid(v, t + tt), c);
    addrd(u, v, c, tt, k, t + 1);
}

void addct(int z, int cn, int t)
{
    if (t > hh)
        return;
    adde(nid(z, t), cn, infc);
    addct(z, cn, t + 1);
}

void buildr(int i)
{
    if (i == mr)
        return;
    addrd(ru[i], rv[i], rc[i], rt[i], rk[i], 0);
    buildr(i + 1);
}

void buildc(int i)
{
    if (i == dc)
        return;
    addct(cz[i], tn + i, 0);
    adde(tn + i, snk, ccap[i]);
    buildc(i + 1);
}

void scan(int u, int e)
{
    if (e == -1)
        return;
    int v = eto[e];
    if (ecap[e] > 0 && lvl[v] < 0)
    {
        lvl[v] = lvl[u] + 1;
        que[qt] = v;
        qt = qt + 1;
    }
    scan(u, enx[e]);
}

void bfstep(int qh)
{
    if (qh >= qt)
        return;
    int u = que[qh];
    scan(u, head[u]);
    bfstep(qh + 1);
}

int bfs()
{
    inilv(0);
    lvl[src] = 0;
    que[0] = src;
    qt = 1;
    bfstep(0);
    return lvl[snk] >= 0;
}

int dfs(int u, int f);

int trye(int u, int f)
{
    int e = cur[u];
    if (e == -1)
        return 0;
    int v = eto[e];
    if (ecap[e] > 0 && lvl[v] == lvl[u] + 1)
    {
        int lim = f;
        if (ecap[e] < lim)
            lim = ecap[e];
        int d = dfs(v, lim);
        if (d > 0)
        {
            ecap[e] = ecap[e] - d;
            ecap[e ^ 1] = ecap[e ^ 1] + d;
            return d;
        }
    }
    cur[u] = enx[e];
    return trye(u, f);
}

int dfs(int u, int f)
{
    if (u == snk)
        return f;
    return trye(u, f);
}

int runfl()
{
    int f = dfs(src, infc);
    if (f == 0)
        return 0;
    return f + runfl();
}

int phase()
{
    if (!bfs())
        return 0;
    copyc(0);
    return runfl() + phase();
}

int main()
{
    scanf("%d %d %d %d", &nz, &mr, &sz, &dc);
    readr(1);
    storrd(0);
    storct(0);
    scanf("%d", &hh);
    tn = nz * (hh + 1);
    src = tn + dc;
    snk = tn + dc + 1;
    inithd(0);
    waitz(1);
    addsr(1);
    buildr(0);
    buildc(0);
    printf("%d", phase());
    return 0;
}