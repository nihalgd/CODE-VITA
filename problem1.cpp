#include <cstdio>

const int maxsz = 50010;

char charr[maxsz];
int lockd[maxsz];
int prevs[maxsz], nexts[maxsz];
int tailp = 0, nodes = 0;

int pools[maxsz], psize = 0;
int hnums[maxsz];
int hadds[maxsz];
int htogs[maxsz];
int hsize = 0;

char outbf[maxsz];
int outln = 0;

void addnod(char chval)
{
    nodes = nodes + 1;
    charr[nodes] = chval;
    lockd[nodes] = 0;
    prevs[nodes] = tailp;
    nexts[nodes] = 0;
    nexts[tailp] = nodes;
    tailp = nodes;
}

void poptal()
{
    int target = tailp;
    tailp = prevs[target];
    nexts[tailp] = 0;
    nodes = nodes - 1;
}

void cutnod(int target)
{
    nexts[prevs[target]] = nexts[target];
    if (nexts[target] != 0)
        prevs[nexts[target]] = prevs[target];
    else
        tailp = prevs[target];
}

void putbak(int target)
{
    nexts[prevs[target]] = target;
    if (nexts[target] != 0)
        prevs[nexts[target]] = target;
    else
        tailp = target;
}

int seekun(int place)
{
    if (place == 0 || charr[place] == '#')
        return 0;
    if (lockd[place] == 0)
        return place;
    return seekun(prevs[place]);
}

void keepct(int target)
{
    cutnod(target);
    pools[psize] = target;
    psize = psize + 1;
}

int dropon()
{
    int found = seekun(tailp);
    if (found == 0)
        return 0;
    keepct(found);
    return 1;
}

int erasek(int place, int kleft)
{
    if (kleft == 0 || place == 0 || charr[place] == '#')
        return 0;
    int before = prevs[place];
    if (lockd[place] == 1)
        return erasek(before, kleft);
    keepct(place);
    return 1 + erasek(before, kleft - 1);
}

void logop(int start, int addit, int togid)
{
    hnums[hsize] = psize - start;
    hadds[hsize] = addit;
    htogs[hsize] = togid;
    hsize = hsize + 1;
}

void doprnt(char chval)
{
    int start = psize;
    if (chval == '~')
    {
        if (dropon())
            logop(start, 0, 0);
        return;
    }
    if (chval >= 'A' && chval <= 'Z')
        dropon();
    addnod(chval);
    logop(start, 1, 0);
}

void doback()
{
    int start = psize;
    if (dropon())
        logop(start, 0, 0);
}

void dolock()
{
    int topid = tailp;
    if (topid == 0 || charr[topid] == '#')
        return;
    lockd[topid] = 1 - lockd[topid];
    logop(psize, 0, topid);
}

void doeras(int kvalue)
{
    int start = psize;
    int total = erasek(tailp, kvalue);
    if (total > 0)
        logop(start, 0, 0);
}

void relink(int count)
{
    if (count == 0)
        return;
    psize = psize - 1;
    putbak(pools[psize]);
    relink(count - 1);
}

void doundo()
{
    if (hsize == 0)
        return;
    hsize = hsize - 1;
    if (hadds[hsize] == 1)
        poptal();
    if (htogs[hsize] != 0)
        lockd[htogs[hsize]] = 1 - lockd[htogs[hsize]];
    relink(hnums[hsize]);
}

void onecmd()
{
    char wordc[16];
    char chval;
    int kvalue;
    if (scanf("%15s", wordc) != 1)
        return;
    if (wordc[0] == 'P')
    {
        scanf(" %c", &chval);
        doprnt(chval);
    }
    else if (wordc[0] == 'B')
        doback();
    else if (wordc[0] == 'L')
        dolock();
    else if (wordc[0] == 'E')
    {
        scanf("%d", &kvalue);
        doeras(kvalue);
    }
    else if (wordc[0] == 'U')
        doundo();
}

void runall(int remain)
{
    if (remain <= 0)
        return;
    onecmd();
    runall(remain - 1);
}

void collct(int place)
{
    if (place == 0)
        return;
    if (charr[place] != '#')
    {
        outbf[outln] = charr[place];
        outln = outln + 1;
    }
    collct(nexts[place]);
}

int main()
{
    int total = 0;
    if (scanf("%d", &total) != 1)
        total = 0;
    runall(total);
    collct(nexts[0]);
    outbf[outln] = '\0';
    printf("%s", outbf);
    return 0;
}