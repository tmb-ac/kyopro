#include <immintrin.h>

struct bit_vector {
	using u32 = uint32_t;
	using i64 = int64_t;
	using u64 = uint64_t;

	static constexpr u32 w = 64;
	vector<u64> block;
	vector<u32> count;
	u32 n, zeros;

	inline u32 get(u32 i) const { return u32(block[i / w] >> (i % w)) & 1u; }
	inline void set(u32 i) { block[i / w] |= u64(1) << (i % w); }

	bit_vector() {}
	bit_vector(int _n) { init(_n); }
	__attribute__((optimize("O3", "unroll-loops"))) void init(int _n) {
		n = zeros = _n;
		block.assign(n / w + 1, 0);
		count.assign(block.size(), 0);
	}

	__attribute__((target("popcnt"))) void build() {
		for (u32 i = 1; i < block.size(); ++i)
			count[i] = count[i - 1] + _mm_popcnt_u64(block[i - 1]);
		zeros = rank0(n);
	}

	inline u32 rank0(u32 i) const { return i - rank1(i); }
	__attribute__((target("bmi2,popcnt"))) inline u32 rank1(u32 i) const {
		return count[i / w] + _mm_popcnt_u64(_bzhi_u64(block[i / w], i % w));
	}
};

template <typename T>
struct WaveletMatrix {
	using u32 = uint32_t;
	using i64 = int64_t;
	using u64 = uint64_t;

	int n, lg;
	vector<T> a;
	vector<bit_vector> bv;

	/// @param length 要素数．各要素は 0 で初期化される．問い合わせの前に build() を呼ぶ．
	WaveletMatrix(u32 length) : n(length), lg(0), a(n) {}
	/// @param A 非負整数の配列．構築直後から問い合わせできる．
	WaveletMatrix(const vector<T>& A) : n(A.size()), a(A) { build(); }

	/// 配列から検索用の表を作る．set() を呼んだ後は再構築する．
	__attribute__((optimize("O3"))) void build() {
		n = a.size();
		if (a.empty()) { lg = 0; bv.clear(); return; }
		for (const auto& x : a) assert(x >= 0);
		lg = bit_width(static_cast<make_unsigned_t<T>>(*max_element(begin(a), end(a))));
		lg = max(lg, 1);
		bv.assign(lg, n);
		vector<T> cur = a, nxt(n);
		for (int h = lg - 1; h >= 0; --h) {
			for (int i = 0; i < n; ++i)
				if ((cur[i] >> h) & 1) bv[h].set(i);
			bv[h].build();
			array<decltype(begin(nxt)), 2> it{begin(nxt), begin(nxt) + bv[h].zeros};
			for (int i = 0; i < n; ++i) *it[bv[h].get(i)]++ = cur[i];
			swap(cur, nxt);
		}
		return;
	}

	/// @param index 更新する添字（0-indexed）．
	/// @param value 設定する非負整数．
	void set(u32 index, const T& value) {
		assert(value >= 0);
		a[index] = value;
	}

	inline pair<u32, u32> succ0(int l, int r, int h) const {
		return make_pair(bv[h].rank0(l), bv[h].rank0(r));
	}

	inline pair<u32, u32> succ1(int l, int r, int h) const {
		u32 l0 = bv[h].rank0(l);
		u32 r0 = bv[h].rank0(r);
		u32 zeros = bv[h].zeros;
		return make_pair(l + zeros - l0, r + zeros - r0);
	}

	/// @param index 取得する添字（0-indexed）．
	/// @return 指定した添字の値．
	T access(u32 index) const {
		T ret = 0;
		for (int h = lg - 1; h >= 0; --h) {
			u32 f = bv[h].get(index);
			ret |= f ? T(1) << h : 0;
			index = f ? bv[h].rank1(index) + bv[h].zeros : bv[h].rank0(index);
		}
		return ret;
	}

	/// @param left 区間の左端（含む，0-indexed）．
	/// @param right 区間の右端（含まない）．
	/// @param rank 小さい順での順位（0-indexed，right-left 未満）．
	/// @return 区間内で小さい順に並べたときの rank 番目の値．
	T kth_smallest(u32 left, u32 right, u32 rank) const {
		T res = 0;
		for (int h = lg - 1; h >= 0; --h) {
			u32 l0 = bv[h].rank0(left), r0 = bv[h].rank0(right);
			if (rank < r0 - l0)
				left = l0, right = r0;
			else {
				rank -= r0 - l0;
				res |= (T)1 << h;
				left += bv[h].zeros - l0;
				right += bv[h].zeros - r0;
			}
		}
		return res;
	}

	/// @param left 区間の左端（含む，0-indexed）．
	/// @param right 区間の右端（含まない）．
	/// @param rank 大きい順での順位（0-indexed，right-left 未満）．
	/// @return 区間内で大きい順に並べたときの rank 番目の値．
	T kth_largest(int left, int right, int rank) {
		return kth_smallest(left, right, right - left - rank - 1);
	}

	/// @param left 区間の左端（含む，0-indexed）．
	/// @param right 区間の右端（含まない）．
	/// @param upper 値の上限（含まない）．
	/// @return upper 未満の要素数．
	int range_freq(int left, int right, T upper) {
		if (upper <= 0 || left == right) return 0;
		using U = make_unsigned_t<T>;
		// 符号ビットへのシフトや、型のビット幅以上のシフトを避ける。
		if (lg < numeric_limits<U>::digits && (static_cast<U>(upper) >> lg)) return right - left;
		int ret = 0;
		for (int h = lg - 1; h >= 0; --h) {
			bool f = (upper >> h) & 1;
			u32 l0 = bv[h].rank0(left), r0 = bv[h].rank0(right);
			if (f) {
				ret += r0 - l0;
				left += bv[h].zeros - l0;
				right += bv[h].zeros - r0;
			} else {
				left = l0;
				right = r0;
			}
		}
		return ret;
	}

	/// @param left 区間の左端（含む，0-indexed）．
	/// @param right 区間の右端（含まない）．
	/// @param lower 値の下限（含む）．
	/// @param upper 値の上限（含まない，lower 以上）．
	/// @return 値が [lower,upper) に入る要素数．
	int range_freq(int left, int right, T lower, T upper) {
		return range_freq(left, right, upper) - range_freq(left, right, lower);
	}

	/// @param left 区間の左端（含む，0-indexed）．
	/// @param right 区間の右端（含まない）．
	/// @param upper 値の上限（含まない）．
	/// @return upper 未満の最大値．該当する値がなければ T(-1)．
	T prev_value(int left, int right, T upper) {
		int cnt = range_freq(left, right, upper);
		return cnt == 0 ? T(-1) : kth_smallest(left, right, cnt - 1);
	}

	/// @param left 区間の左端（含む，0-indexed）．
	/// @param right 区間の右端（含まない）．
	/// @param lower 値の下限（含む）．
	/// @return lower 以上の最小値．該当する値がなければ T(-1)．
	T next_value(int left, int right, T lower) {
		int cnt = range_freq(left, right, lower);
		return cnt == right - left ? T(-1) : kth_smallest(left, right, cnt);
	}
};
