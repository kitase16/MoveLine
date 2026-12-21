#pragma once
#include <cstdint>
#include <cmath>
#include <functional>
#include <algorithm>
#include <random>

template<class T> using Point = std::pair<T, T>;
template<class T> using Size = std::pair<T, T>;

//#define x first
//#define y second
#define X first
#define Y second

template<std::intmax_t W,std::intmax_t H>
class CBitmap16 {
public:
	struct Bits4 {
		union {
			struct { std::uint16_t _; };
			union {
				struct {
					std::uint16_t R : 4;
					std::uint16_t G : 4;
					std::uint16_t B : 4;
					std::uint16_t A : 4;
				};
				struct {
					std::uint16_t RGBA;

				};

			};
		};

		//BitMAP4& Self = *this;

		void SetR(const std::int8_t& r) {
			this->R = r;
		};
		void SetG(const std::int8_t& g) {
			this->G = g;
		};
		void SetB(const std::int8_t& b) {
			this->B = b;
		};
		void SetA(const std::int8_t& a) {
			this->A = a;
		};
		void SetRGBA(std::uint16_t Color) {
			this->_ = Color;
		};
		
	};
	std::intmax_t Width() {
		return W;
	};
	std::intmax_t Height() {
		return H;
	};
	Bits4& Index(std::intmax_t X, std::intmax_t Y) {
		return BMP[Y][X];
	};

	const Bits4& GetPixel(std::intmax_t X, std::intmax_t Y) {
		if (X < 0) {  return {}; }
		if (Y < 0) {  return {}; }
		if (X >= W) { return {}; }
		if (Y >= H) { return {}; }
		return BMP[Y][X];
	};
	bool SetPixel(const Point<std::intmax_t>& P, const Bits4& B) {
		if (P.X < 0) { return false; }
		if (P.Y < 0) { return false; }
		if (P.X >= W) { return false; }
		if (P.Y >= H) { return false; }

		Index(P.X, P.Y) = B;
		
		return true;
	}

	bool IsAreaIn(const Point <std::intmax_t>& P) {
		if (P.X < 0) { return false; }
		if (P.Y < 0) { return false; }
		if (P.X >= W) { return false; }
		if (P.Y >= H) { return false; }

		return true;
	}


protected:

	Bits4 BMP[H][W] = { {}, };
};
template<class T,std::intmax_t Width,std::intmax_t Height>
bool WriteNPixelH(CBitmap16<Width, Height>& BMP,const Point<std::intmax_t>& Pos, const T& Pix,const typename CBitmap16<Width,Height>::Bits4& C) {



	for (T i = 0; i < sizeof(T) * CHAR_BIT; i++) {
		if (Pix && (1 << i)) {
			BMP.SetPixel(Pos.X + i, Pos.Y) = C;
		}
	}

	return true;

}
template<class T,std::intmax_t Width,std::intmax_t Height>
bool WriteNPixelV(CBitmap16<Width, Height>& BMP,const Point<std::intmax_t>& Pos, const T& Pix,const typename CBitmap16<Width,Height>::Bits4& C) {

	for (T i = 0; i < sizeof(T) * CHAR_BIT; i++) {
		if (Pix && (1 << i)) {
			BMP.SetPixel(Pos.X, Pos.Y+i) = C;
		}
	}

	return true;

}
template<std::intmax_t Width,std::intmax_t Height>
bool Line(CBitmap16<Width, Height>& BMP, std::intmax_t X1, std::intmax_t Y1, std::intmax_t X2, std::intmax_t Y2, const typename CBitmap16<Width, Height>::Bits4& P) {

	std::intmax_t X = X2 - X1;
	std::intmax_t Y = Y2 - Y1;

	//double D = Y / static_cast<double>(X);
	double V = X / static_cast<double>(Y);
	for (std::intmax_t i = 0; i < X; i++) {
		for (std::intmax_t j = 0; j <= V; j++) {
			BMP.SetPixel({ X1 + i, Y1 + (V * i) + j }, P);
		}
	}

	return true;
}

template<std::intmax_t Width,std::intmax_t Height>
bool Circle(CBitmap16<Width, Height>& BMP, Point<std::intmax_t> Centor, std::intmax_t R, const typename CBitmap16<Width, Height>::Bits4& P) {

	auto HP = [](const auto& A, const auto& B) {auto AB = std::sqrt(A * A + B * B); return AB; };

	for (std::intmax_t y = -R; y <= R * 2; y++) {
		for (std::intmax_t x = -R; x <= R * 2; x++) {
			auto H = HP(x, y);
			if (H > (R - 1) && H < (R + 1)) { BMP.SetPixel({Centor.X+x,Centor.Y+y}, P); }
		}
	}

	return true;
}
template<std::intmax_t Width,std::intmax_t Height>
bool Paint(CBitmap16<Width, Height>& BMP, Point<std::intmax_t> Pos, const typename CBitmap16<Width, Height>::Bits4& P) {

	auto C1 = BMP.GetPixel(Pos.X, Pos.Y);
	std::function<bool(CBitmap16<Width, Height>& BMP, const Point<std::intmax_t>& Pos,
		const typename CBitmap16<Width, Height>::Bits4& P, const Point<intmax_t>& Po,
		const typename CBitmap16<Width, Height>::Bits4& UC, const typename CBitmap16<Width, Height>::Bits4& C)
	> A;

	A = [&A](CBitmap16<Width, Height>& BMP, const Point<std::intmax_t>& Pos, const typename CBitmap16<Width, Height>::Bits4& P, const Point<intmax_t>& Po, const typename CBitmap16<Width, Height>::Bits4& UC, const typename CBitmap16<Width, Height>::Bits4& C)->bool 
		{

			static Point<std::intmax_t> S[] = { { Po.X + 1 ,Po.Y },{ Po.X ,Po.Y - 1 },{ Po.X ,Po.Y + 1 },{ Po.X ,Po.Y - 1 } };

			//std::random_device rd;

			static std::random_device rd;
			static std::mt19937 gen(rd());
			std::shuffle(&S[0], &S[4], gen);


			auto C2 = BMP.GetPixel(Po.X+1, Po.Y+1);

		BMP.SetPixel({ Po.X, Po.Y }, P);
		if (UC.R == C.R && UC.B == C.B && UC.G == C.G) {
			auto S0 = BMP.GetPixel(S[0].X, S[0].Y);
			auto S1 = BMP.GetPixel(S[1].X, S[1].Y);
			auto S2 = BMP.GetPixel(S[2].X, S[2].Y);
			auto S3 = BMP.GetPixel(S[3].X, S[3].Y);
			if (S0._ == UC._) A(BMP,Pos,P,S[0], C2,C);
			if (S1._ == UC._) A(BMP,Pos,P,S[1], C2,C);
			if (S2._ == UC._) A(BMP,Pos,P,S[2], C2,C);	
			if (S3._ == UC._) A(BMP,Pos,P,S[3], C2,C);
		}

		return true;
	};

	A(BMP,Pos,P,Pos, C1,C1);


	return true;
}
