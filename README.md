(Codex が生成した README.md)
# kyopro

**考える時間を増やすための、競技プログラミングの道具箱。**

C++のアルゴリズム実装、VS Codeスニペット、AHC向けの探索テンプレートをまとめています。
問題を解く中で得た知識を、次の問題で使える形にして蓄積するためのリポジトリです。

**[アルゴリズム実装](#アルゴリズム実装) · [スニペット](#スニペット) · [AHC](#ahc) · [実行方法](#実行方法)**

## アルゴリズム実装

用途から探せる主要な実装の一覧です。

| 分野 | 実装 | 用途・キーワード |
| :--- | :--- | :--- |
| 木 | [Heavy-Light Decomposition](library/HLD.hpp) | 木のパス・部分木を区間に分解 |
| 木 | [LCA](library/lca.cpp) | 最小共通祖先 |
| 区間処理 | [Segment Tree Beats](library/beats.hpp) / [使用例](library/beats_example.cpp) | 複雑な区間更新を扱うセグメント木 |
| 区間処理 | [Wavelet Matrix](library/wavelet-matrix.hpp) | 値の大小に着目した区間クエリ |
| 最適化 | [Convex Hull Trick](library/cht.hpp) | 直線群を使った最適化 |
| 数列・多項式 | [Bostan–Mori](library/bostan_mori.hpp) | 有理形式の母関数の係数計算 |
| 集合 | [Union-Find](library/dsu.cpp) / [ポテンシャル付き](library/dsu_potential.cpp) / [モノイド付き](library/dsu_monoid.cpp) | 連結成分と付加情報の管理 |
| 数学 | [modint](library/modint.cpp) / [行列累乗](library/matrix_power.cpp) | 剰余演算・行列による遷移 |
| 累積和 | [1次元](library/sum1d.cpp) / [2次元](library/sum2d.cpp) / [3次元](library/sum3d.cpp) | 領域内の集計 |
| 幾何 | [長方形の和集合の面積](library/Area_of_Union_of_Rectangles.cpp) | 複数の長方形が覆う面積 |

実装全体は [`library/`](library/) にあります。整理・作成途中のコードは [`library/todo/`](library/todo/) に分けています。

## スニペット

[`cpp.json`](cpp.json) に、C++の定型処理とアルゴリズムをまとめています。

- **基本操作** — 入出力、最大・最小値の更新、二分探索、ランレングス圧縮
- **データ構造** — 遅延セグメント木、永続セグメント木、SWAG、区間をsetで管理
- **グラフ** — トポロジカルソート、ポテンシャル付きUnion-Find、ACLのフロー・強連結成分分解
- **数学・幾何** — 組合せ、畳み込み、xor基底、多倍長整数、偏角ソート、複素数
- **アルゴリズム** — Mo's algorithm、桁DP、ダブリング、最長増加部分列

VS CodeのC++用ユーザースニペットに登録し、各項目の `prefix` から展開できます。
既存のスニペットがある場合は、必要な項目を追加してください。

## AHC

[`ahc/`](ahc/) には、ヒューリスティック問題向けの探索・実験用コードを置いています。

| ファイル | 内容 |
| :--- | :--- |
| [`sa.cpp`](ahc/sa.cpp) | 焼きなまし法のテンプレート |
| [`bs.cpp`](ahc/bs.cpp) | ビームサーチの実装 |
| [`optimize.py`](ahc/optimize.py) | Optunaを使ったパラメータ調整 |

問題に合わせて、状態・遷移・評価関数やパラメータの探索範囲を組み替えて使います。

## 実行方法

リポジトリのルートにC++のソースファイルを用意し、次のように実行します。

```bash
# 例: 自分で用意した solution.cpp をコンパイル・実行
./do.sh solution.cpp < input.txt

# 使用するコンパイラを指定する場合
CXX=g++ ./do.sh solution.cpp < input.txt

# AtCoder Libraryの場所を指定する場合
ACL_DIR=/path/to/ac-library CXX=g++ ./do.sh solution.cpp < input.txt
```

`do.sh` は既定で `g++-15` と GNU C++23 を使用します。
`bits/stdc++.h` のプリコンパイル済みヘッダーをキャッシュし、繰り返しのコンパイルに再利用します。
ソースが `boost/multiprecision/cpp_int.hpp` を直接includeしている場合は、Boost用のキャッシュを使います。

ライブラリには、`ll` などの型エイリアスや共通ヘッダーを提出コード側で用意する形式のものがあります。
AtCoder LibraryやGCC固有の機能を使う実装もあるため、利用時は各ファイルの依存関係を確認してください。

---

学習・コンテストでの利用に合わせて継続的に更新しています。各実装の前提条件や対応する操作は、コード内のコメントとあわせて参照してください。
