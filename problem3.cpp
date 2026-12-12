#include <cstdio>
const int maxs = 666624;
const int bigv = 1000000000;

int nn, mm, bb, kk, rr, cc, src, dst, full;
int tim[31][31], oxy[31][31], cid[31][31];
int wbit[31], stn[31];
int dist[maxs], pos[maxs], harr[maxs], hsz = 0;

void fillit(int lo, int hi)
{
    if (hi - lo == 1)
    {
        dist[lo] = bigv;
        pos[lo] = -1;
        return;
    }
    int mid = (lo + hi) / 2;
    fillit(lo, mid);
    fillit(mid, hi);
}

void readed(int i)
{
    if (i == mm)
        return;
    int u, v, t, o;
    scanf("%d %d %d %d", &u, &v, &t, &o);
    tim[u][v] = t;
    tim[v][u] = t;
    oxy[u][v] = o;
    oxy[v][u] = o;
    readed(i + 1);
}

void readwk(int i)
{
    if (i == kk)
        return;
    int w;
    scanf("%d", &w);
    wbit[w] = 1 << i;
    readwk(i + 1);
}

void readst(int i)
{
    if (i == rr)
        return;
    int s;
    scanf("%d", &s);
    stn[s] = 1;
    readst(i + 1);
}

void readcl(int i)
{
    if (i == cc)
        return;
    int u, v;
    scanf("%d %d", &u, &v);
    cid[u][v] = i + 1;
    cid[v][u] = i + 1;
    readcl(i + 1);
}

void swp(int i, int j)
{
    int t = harr[i];
    harr[i] = harr[j];
    harr[j] = t;
    pos[harr[i]] = i;
    pos[harr[j]] = j;
}

void upp(int i)
{
    if (i == 0)
        return;
    int par = (i - 1) / 2;
    if (dist[harr[par]] > dist[harr[i]])
    {
        swp(par, i);
        upp(par);
    }
}

void dwn(int i)
{
    int lef = 2 * i + 1;
    int rig = lef + 1;
    int sml = i;
    if (lef < hsz && dist[harr[lef]] < dist[harr[sml]])
        sml = lef;
    if (rig < hsz && dist[harr[rig]] < dist[harr[sml]])
        sml = rig;
    if (sml != i)
    {
        swp(sml, i);
        dwn(sml);
    }
}

void relx(int id)
{
    if (pos[id] < 0)
    {
        pos[id] = hsz;
        harr[hsz] = id;
        hsz = hsz + 1;
    }
    upp(pos[id]);
}

void popmin()
{
    hsz = hsz - 1;
    pos[harr[0]] = -1;
    if (hsz > 0)
    {
        harr[0] = harr[hsz];
        pos[harr[0]] = 0;
        dwn(0);
    }
}

int stid(int u, int o, int w, int c)
{
    return u * 21504 + o * 1024 + w * 32 + c;
}

void tryv(int u, int o, int w, int c, int d, int v)
{
    if (v > nn)
        return;
    if (tim[u][v] > 0 && oxy[u][v] <= o)
    {
        int ci = cid[u][v];
        int ok = 1;
        int nc = c;
        if (ci > 0)
        {
            if ((c >> (ci - 1)) & 1)
                ok = 0;
            else
                nc = c | (1 << (ci - 1));
        }
        if (ok)
        {
            int nox = o - oxy[u][v];
            if (stn[v])
                nox = bb;
            int nw = w | wbit[v];
            int nd = d + tim[u][v];
            int nid = stid(v, nox, nw, nc);
            if (nd < dist[nid])
            {
                dist[nid] = nd;
                relx(nid);
            }
        }
    }
    tryv(u, o, w, c, d, v + 1);
}
int solve()
{
    int sid = stid(src, bb, wbit[src], 0);
    dist[sid] = 0;
    relx(sid);
    while (hsz > 0)
    {
        int id = harr[0];
        int d = dist[id];
        popmin();
        int c = id % 32;
        int w = (id / 32) % 32;
        int o = (id / 1024) % 21;
        int u = id / 21504;
        if (u == dst && w == full)
            return d;
        tryv(u, o, w, c, d, 1);
    }
    return -1;
}
int main()
{
    scanf("%d %d %d %d", &nn, &mm, &bb, &kk);
    readed(0);
    readwk(0);
    scanf("%d", &rr);
    readst(0);
    scanf("%d", &cc);
    readcl(0);
    scanf("%d %d", &src, &dst);
    full = (1 << kk) - 1;
    fillit(0, maxs);
    printf("%d", solve());
    return 0;
}