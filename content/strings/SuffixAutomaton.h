/**
 * Author: Adamant
 * Date: 2026-11-23
 * Description: Automat sufiksowy, budowany online. Stan 0 to korzeń, stany to $[0, \texttt{sz})$ (co najwyżej $2n-1$).
 *  \texttt{add\_letter(c)} dokleja literę $c \in [0, A)$ na koniec słowa.
 *  Ścieżki z korzenia odpowiadają dokładnie różnym podsłowom $s$; \texttt{to[v][c]} = przejście (0 = brak).
 *  Stan $v$ to klasa podsłów o tym samym zbiorze pozycji końców wystąpień:
 *  są to sufiksy najdłuższego z nich, o długościach $(\texttt{len[suflink[v]]}, \texttt{len[v]}]$.
 *  \texttt{suflink[v]} = stan najdłuższego sufiksu spoza klasy; linki tworzą drzewo z korzeniem 0.
 *  \texttt{pwyst[v]} = pozycja końca (1-indeksowana) pierwszego wystąpienia, czyli słowo $t$ ze stanu $v$
 *  zaczyna się po raz pierwszy na pozycji $\texttt{pwyst[v]} - |t|$ (0-indeksowanej).
 *  Stan prefiksowy to stan, którego najdłuższe słowo jest prefiksem $s$ (\texttt{last} z kolejnych
 *  wywołań; pozostałe to kopie \texttt{cl}); dla $v \ne 0$ zachodzi to wtw. \texttt{pwyst[v] == len[v]}. Zastosowania:\\
 *  \textbf{różne podsłowa}: ich liczba to $\sum_{v \ge 1} \texttt{len[v]} - \texttt{len[suflink[v]]}$;\\
 *  \textbf{liczba wystąpień}: \texttt{cnt[v] = 1} dla stanów prefiksowych, potem w kolejności malejących \texttt{len}
 *  \texttt{cnt[suflink[v]] += cnt[v]}, wtedy $t$ występuje \texttt{cnt[v]} razy, gdzie $v$ to stan $t$;\\
 *  \textbf{sufiksy $s$}: stany na ścieżce linków od \texttt{last} do 0;\\
 *  \textbf{najdłuższe wspólne podsłowo z $t$}: idziemy po $t$ trzymając stan $v$ i długość $l$; gdy brak
 *  przejścia, to \texttt{v = suflink[v], l = len[v]}, aż do przejścia lub $v = 0$; wynik to $\max l$.\\
 *  Dla wielu testów wyzerować \texttt{to} i \texttt{suflink} dla stanów $[0, \texttt{sz})$, \texttt{sz = 1, last = 0}.
 * Usage: for (char c : s) add_letter(c - 'a');
 * Time: $O(26N) lub O(log(A)N)$
 * Status: stress-tested a bit
 */

const int N = 5e5;
const int A = 26;
int len[2*N];
int suflink[2*N];
int pwyst[2*N];
array<int, A> to[2*N];
int sz = 1, last = 0;
void add_letter(char c) {
    int p = last;
    last = sz++;
    len[last] = pwyst[last] = len[p] + 1;
    for(; to[p][c] == 0; p = suflink[p]) {
        to[p][c] = last;
    }
    int q = to[p][c];
    if(q == last) {
        return;
    }
    if(len[q] == len[p] + 1) {
        suflink[last] = q;
        return;
    }
    int cl = sz++;
    to[cl] = to[q];
    suflink[cl] = suflink[q];
    pwyst[cl] = pwyst[q];
    len[cl] = len[p] + 1;
    suflink[q] = suflink[last] = cl;
    for(; to[p][c] == q; p = suflink[p]) {
        to[p][c] = cl;
    }
}