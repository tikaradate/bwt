#include <bits/stdc++.h>

using namespace std;

vector <int> cyclic_shifts(string const& w){
    // counting sort
    int n = w.size();
    const int alphabet = 256;
    vector<int> p(n), cnt(max(alphabet, n), 0);
    for(int i = 0; i < n; ++i) 
        cnt[w[i]]++;

    for(int i = 1; i < alphabet; ++i)
        cnt[i] += cnt[i-1];

    for(int i = n-1; i >= 0; --i)
        p[--cnt[w[i]]] = i;

    // equivalence classes
    vector<int> c(n);
    int classes = 1;
    c[p[0]] = 0;

    for(int i = 1; i < n; ++i){
        if(w[p[i]] != w[p[i-1]]) classes++;
        c[p[i]] = classes - 1;
    }

    // iterating
    vector<int> pn(n), cn(n);
    for(int h = 0; (1 << h) < n; ++h){
        for(int i = 0; i < n; ++i){
            pn[i] = p[i] - (1 << h);
            if(pn[i] < 0) pn[i] += n;
        }

        fill(cnt.begin(), cnt.begin() + classes, 0);
        for(int i = 0; i < n; ++i)
            cnt[c[pn[i]]]++;

        for (int i = 1; i < classes; i++)
            cnt[i] += cnt[i-1];
        for (int i = n-1; i >= 0; i--)
            p[--cnt[c[pn[i]]]] = pn[i];
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; i++) {
            pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << h)) % n]};
            pair<int, int> prev = {c[p[i-1]], c[(p[i-1] + (1 << h)) % n]};
            if (cur != prev)
                ++classes;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }
    return p;
}


vector<int> suffix_array(string w){
    vector<int> sorted_shifts = cyclic_shifts(w);
    return sorted_shifts;
}

string bwt_core(string w, bool terminated) {
    if (terminated) {
        if (w.empty() || w.back() != '$')
            w.push_back('$');
    } else {
        if (!w.empty() && w.back() == '$')
            w.pop_back();
    }

    vector<int> sa = suffix_array(w);
    int n = (int)w.size();

    string L(n, '?');
    for (int i = 0; i < n; ++i) {
        int start = sa[i];
        int prev  = (start - 1 + n) % n;
        L[i] = w[prev];
    }
    return L;
}


string bwt(string w) {
    return bwt_core(std::move(w), true);
}

string cbwt(string w) {
    return bwt_core(std::move(w), false);
}


string inverse_bwt(string L){
    vector<int> count(256, 0);
    for(char ch : L) count[ch]++;

    vector<int> start(256, 0);
    int sum = 0;
    for(int c = 0; c < 256; ++c){
        start[c] = sum;
        sum += count[c];
    }

    int n = L.size();
    vector<int> occ(256, 0), next(n);
    for(int i = 0; i < n; ++i){
        char ch = L[i];
        int r = occ[ch]++;
        int j = start[ch] + r;
        next[j] = i;
    }   

    int cur = next[0];
    string w;
    for(int i = 1; i < n; ++i){
        cur = next[cur];
        w.push_back(L[cur]);
    }

    return w + "$";    
}


int main(){
    string w;
    cin >> w;
    
    //cout << bwt(w) << endl;
    //cout << cbwt(w) << endl;

    string a = bwt(w);
    cout << inverse_bwt(a) << endl;
}