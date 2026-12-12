#include <cstdio>

const int maxst = 80000;
const int maxhp = 400000;
const int bigv = 1000000000;

char gr[22][22];
int rows, cols, maxox, kcnt;
int srow, scol;
int dist[maxst];
int hkey[maxhp], hval[maxhp], hsz = 0;
int drr[4] = {-1, 1, 0, 0};
int dcc[4] = {0, 0, -1, 1};

void fillit(int lo, int hi)
{
    if (lo >= hi)
        return;
    if (hi - lo == 1)
    {
        dist[lo] = bigv;
        return;
    }
    int mid = (lo + hi) / 2;
    fillit(lo, mid);
    fillit(mid, hi);
}

void readcl(int r, int c)
{
    if (c == cols)
        return;
    scanf(" %c", &gr[r][c]);
    if (gr[r][c] == 'S')
    {
        srow = r;
        scol = c;
    }
    readcl(r, c + 1);
}

void readrw(int r)
{
    if (r == rows)
        return;
    readcl(r, 0);
    readrw(r + 1);
}

void swapit(int i, int j)
{
    int tk = hkey[i];
    int tv = hval[i];
    hkey[i] = hkey[j];
    hval[i] = hval[j];
    hkey[j] = tk;
    hval[j] = tv;
}

void uphp(int i)
{
    if (i == 0)
        return;
    int par = (i - 1) / 2;
    if (hkey[par] > hkey[i])
    {
        swapit(par, i);
        uphp(par);
    }
}

void downhp(int i)
{
    int lef = 2 * i + 1;
    int rig = lef + 1;
    int sml = i;
    if (lef < hsz && hkey[lef] < hkey[sml])
        sml = lef;
    if (rig < hsz && hkey[rig] < hkey[sml])
        sml = rig;
    if (sml != i)
    {
        swapit(sml, i);
        downhp(sml);
    }
}

void pushit(int key, int val)
{
    hkey[hsz] = key;
    hval[hsz] = val;
    hsz = hsz + 1;
    uphp(hsz - 1);
}

void popmin()
{
    hsz = hsz - 1;
    hkey[0] = hkey[hsz];
    hval[0] = hval[hsz];
    downhp(0);
}

int stid(int r, int c, int o, int m)
{
    return ((r * cols + c) * 6 + o) * 32 + m;
}

void step(int r, int c, int o, int m, int d, int idx)
{
    int nr = r + drr[idx];
    int nc = c + dcc[idx];
    if (nr < 0 || nc < 0 || nr >= rows || nc >= cols)
        return;
    char ch = gr[nr][nc];
    int cost = 1;
    int nox = o;
    int nmk = m;
    if (ch == '#')
        return;
    if (ch == 'M')
        cost = 3;
    else if (ch == 'F')
    {
        if (o < 1)
            return;
        cost = 2;
        nox = o - 1;
    }
    else if (ch == 'O' || ch == '0')
        nox = maxox;
    else if (ch >= 'a' && ch < 'a' + kcnt)
        nmk = m | (1 << (ch - 'a'));
    else if (ch >= 'A' && ch < 'A' + kcnt)
    {
        if (((m >> (ch - 'A')) & 1) == 0)
            return;
    }
    int nd = d + cost;
    int nid = stid(nr, nc, nox, nmk);
    if (nd < dist[nid])
    {
        dist[nid] = nd;
        pushit(nd, nid);
    }
}

void trydir(int r, int c, int o, int m, int d, int idx)
{
    if (idx == 4)
        return;
    step(r, c, o, m, d, idx);
    trydir(r, c, o, m, d, idx + 1);
}

int solve()
{
    int sid = stid(srow, scol, maxox, 0);
    dist[sid] = 0;
    pushit(0, sid);
    while (hsz > 0)
    {
        int d = hkey[0];
        int id = hval[0];
        popmin();
        if (d > dist[id])
            continue;
        int m = id % 32;
        int o = (id / 32) % 6;
        int cell = id / 192;
        int c = cell % cols;
        int r = cell / cols;
        if (gr[r][c] == 'X')
            return d;
        trydir(r, c, o, m, d, 0);
    }
    return -1;
}
int main()
{
    scanf("%d %d %d %d", &rows, &cols, &maxox, &kcnt);
    readrw(0);
    fillit(0, maxst);
    printf("%d", solve());
    return 0;
}