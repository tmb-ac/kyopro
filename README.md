(Codex が生成した README.md)
# kyopro

[![tmb の AtCoder Rating](https://badges.riever.dev/atcoder/tmb.svg)](https://atcoder.jp/users/tmb)
[![tmb の AtCoder Heuristic Rating](https://atrating.baoshuo.dev/rating?username=tmb&type=heuristic&style=flat)](https://atcoder.jp/users/tmb?contestType=heuristic)
[![GNU C++23](https://img.shields.io/badge/GNU-C%2B%2B23-00599C)](#実行方法)

**考える時間を増やすための，競技プログラミングの道具箱．**

C++のアルゴリズム実装，VS Codeスニペット，AHC向けの探索テンプレートをまとめています．
問題を解く中で得た知識を，次の問題で使える形にして蓄積するためのリポジトリです．

**[アルゴリズム実装](#アルゴリズム実装) · [スニペット](#スニペット) · [AHC](#ahc) · [実行方法](#実行方法)**

## アルゴリズム実装

用途から探せる主要な実装の一覧です．

| 分野 | 実装 | 用途・キーワード |
| :--- | :--- | :--- |
| 木 | [Heavy-Light Decomposition](library/HLD.hpp) | 木のパス・部分木を区間に分解 |
| 木 | [LCA](library/lca.cpp) | 最小共通祖先 |
| 木 | [全方位木DP](library/rerooting.hpp) / [使用例](library/rerooting_example.cpp) | 各頂点を根としたDP・重み付きの距離の総和 |
| 区間処理 | [Segment Tree Beats](library/beats.hpp) / [使用例](library/beats_example.cpp) | 複雑な区間更新を扱うセグメント木 |
| 区間処理 | [Wavelet Matrix](library/wavelet-matrix.hpp) | 値の大小に着目した区間クエリ |
| 最適化 | [Convex Hull Trick](library/cht.hpp) | 直線群を使った最適化 |
| 数列・多項式 | [Bostan–Mori](library/bostan_mori.hpp) | 有理形式の母関数の係数計算 |
| 集合 | [Union-Find](library/dsu.cpp) / [ポテンシャル付き](library/dsu_potential.cpp) / [モノイド付き](library/dsu_monoid.cpp) | 連結成分と付加情報の管理 |
| 数学 | [modint](library/modint.cpp) / [行列累乗](library/matrix_power.cpp) | 剰余演算・行列による遷移 |
| 累積和 | [1次元](library/sum1d.cpp) / [2次元](library/sum2d.cpp) / [3次元](library/sum3d.cpp) / [任意次元](library/sumnd.hpp) | 領域内の集計 |
| 幾何 | [長方形の和集合の面積](library/Area_of_Union_of_Rectangles.cpp) | 複数の長方形が覆う面積 |

実装全体は [`library/`](library/) にあります．整理・作成途中のコードは [`library/todo/`](library/todo/) に分けています．

## ライブラリ追加TODO

2000を目指し，本番での実装時間とミスを減らすために整備する候補です．

- [x] **全方位木DP** — 汎用実装，重み付きの距離の総和の使用例，比較テスト
- [ ] **Dijkstra・0-1 BFS** — 多始点，経路・辺番号の復元
- [ ] **座標圧縮** — 圧縮，元の値への復元，未登録の値の `lower_bound`
- [ ] **ACL文字列スニペット** — Z algorithm，Suffix Array，LCP配列
- [ ] **素因数分解・約数列挙** — 試し割り，最小素因数テーブル
- [ ] **Trie・Binary Trie** — 接頭辞の個数，追加・削除，XOR最小値・最大値
- [ ] **Fenwick Tree** — ACLの使用例，転倒数の計算例

### 任意次元累積和の使い方

`sumnd<T>` は各軸の長さを指定して生成し，点の値を加算してから `build()` を一度だけ呼びます．
既存の1〜3次元累積和とは異なり，座標は0-indexedで区間の両端を含みます．

```cpp
sumnd<ll> sum({3,4,5}); // 各軸の長さ
sum.add({1,2,3},7);
sum.build();
ll ans=sum.get_sum({0,1,2},{2,3,4}); // 7
ll pref=sum.get_prefix({1,2,3}); // 7
```

最後の軸が最も速く変化する順に平坦化します．各軸の長さが10なら，6桁の整数をそのまま添字として `add_flat(i,v)`，`get_prefix_flat(i)` に渡せます．
次元数を `D`，全軸のサイズの積を `M` とすると，空間計算量は O(M+D)，構築は O(DM)，領域和の取得は O(D+2^D)，平坦化済みの累積和取得は O(1) です．

提出時は `sumnd` スニペットを展開してください．数値型は総和と包除原理の計算結果が収まる型を指定します．

### 全方位木DPの使い方

`Rerooting<State>` に辺を追加し，次の3つの処理とマージの単位元を `build()` に渡します．

| 処理 | 意味 | 距離の総和の場合（状態は `{sum, count}`） |
| :--- | :--- | :--- |
| `merge(a, b)` | 隣接頂点から来た情報をマージ | `{a.sum + b.sum, a.count + b.count}` |
| `add_vertex(a, v)` | 頂点 `v` 自身を加える | `{a.sum, a.count + 1}` |
| `lift(a, from, to, cost)` | `from` 側の情報を `to` から見た情報へ変換 | `{a.sum + a.count * cost, a.count}` |

```cpp
Rerooting<State> dp(N);
dp.add_edge(u, v, w); // 頂点は0-indexed．重みを省略すると1．
auto answer = dp.build(State{0, 0}, merge_state, add_vertex, lift);
// answer[v]: 頂点vを根としたDP値．上の例なら answer[v].sum が距離の総和．
```

`merge` には結合則と単位元が必要で，逆元や可換性は不要です．
非可換の場合は，各頂点に辺を追加した順にマージします．
各操作と状態のコピーが定数時間なら，全体の時間・空間計算量は `O(N)` です．
再帰を使わないため，深い木でも利用できます．

実行できる例は [`library/rerooting_example.cpp`](library/rerooting_example.cpp) にあります．
この使用例は実装を埋め込んだ1ファイルで，自作ヘッダーなしでコンパイルできます．

AtCoderへの提出では，次の手順でスニペットを展開します．

1. 提出用の `.cpp` の `main()` より前で，`rerooting` または `zenhoui` を展開する．
2. `State` と，その直後にある通常の関数 `merge_state`・`add_vertex`・`lift` を問題に合わせて変更する．
3. `main()` 内で辺を追加し，上の3関数を指定して `build()` を呼ぶ．

マージ用の関数は，標準ライブラリの `merge` と名前が衝突しないよう `merge_state` としています．ラムダ式は不要です．

スニペットには `Rerooting` の実装本体が入っているため，`#include "rerooting.hpp"` は不要です．
`hpp` は保管・テスト用，提出時はスニペットを展開する運用です．

比較テストは次のコマンドで実行できます．

```bash
g++ -std=c++23 -O2 -Wall -Wextra -pedantic tests/rerooting_test.cpp -o /tmp/rerooting_test
/tmp/rerooting_test
```

## スニペット

[`cpp.json`](cpp.json) に，C++の定型処理とアルゴリズムをまとめています．

- **基本操作** — 入出力，最大・最小値の更新，二分探索，ランレングス圧縮
- **データ構造** — 遅延セグメント木，永続セグメント木，SWAG，区間をsetで管理
- **グラフ** — トポロジカルソート，ポテンシャル付きUnion-Find，ACLのフロー・強連結成分分解
- **数学・幾何** — 組合せ，畳み込み，xor基底，多倍長整数，偏角ソート，複素数
- **アルゴリズム** — Mo's algorithm，桁DP，ダブリング，最長増加部分列

VS CodeのC++用ユーザースニペットに登録し，各項目の `prefix` から展開できます．
既存のスニペットがある場合は，必要な項目を追加してください．

## AHC

[`ahc/`](ahc/) には，ヒューリスティック問題向けの探索・実験用コードを置いています．

| ファイル | 内容 |
| :--- | :--- |
| [`sa.cpp`](ahc/sa.cpp) | 焼きなまし法のテンプレート |
| [`bs.cpp`](ahc/bs.cpp) | ビームサーチの実装 |
| [`optimize.py`](ahc/optimize.py) | Optunaを使ったパラメータ調整 |

問題に合わせて，状態・遷移・評価関数やパラメータの探索範囲を組み替えて使います．

## 実行方法

リポジトリのルートにC++のソースファイルを用意し，次のように実行します．

```bash
# 例: 自分で用意した solution.cpp をコンパイル・実行
./do.sh solution.cpp < input.txt

# 使用するコンパイラを指定する場合
CXX=g++ ./do.sh solution.cpp < input.txt

# AtCoder Libraryの場所を指定する場合
ACL_DIR=/path/to/ac-library CXX=g++ ./do.sh solution.cpp < input.txt
```

`do.sh` は既定で `g++-15` と GNU C++23 を使用します．
`bits/stdc++.h` のプリコンパイル済みヘッダーをキャッシュし，繰り返しのコンパイルに再利用します．
ソースが `boost/multiprecision/cpp_int.hpp` を直接includeしている場合は，Boost用のキャッシュを使います．

ライブラリには，`ll` などの型エイリアスや共通ヘッダーを提出コード側で用意する形式のものがあります．
AtCoder LibraryやGCC固有の機能を使う実装もあるため，利用時は各ファイルの依存関係を確認してください．

---

学習・コンテストでの利用に合わせて継続的に更新しています．各実装の前提条件や対応する操作は，コード内のコメントとあわせて参照してください．
