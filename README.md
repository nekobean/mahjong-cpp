# mahjong-cpp

## About

日本のリーチ麻雀のルールで、点数や期待値計算を行う C++ ライブラリです。

Miscellaneous programs about Japanese Mahjong

## 麻雀何切るシミュレーター

このライブラリを使った期待値計算機能を Web アプリにしたものを以下に公開しています。

[麻雀何切るシミュレーター](https://pystyle.info/apps/mahjong-nanikiru-simulator/)

![麻雀何切るシミュレーター](docs/mahjong-nanikiru-simulator.png)

## Reference

アルゴリズムに関しましては、以下のページを参考にさせていただいております。

- [tomohxx](https://github.com/tomohxx) 氏: [麻雀アルゴリズム](https://tomohxx.github.io/mahjong-algorithm-book/)
  - 得点期待値、和了確率、向聴数などのアルゴリズムや実装方法について紹介されています。
- [zurukumo](https://github.com/zurukumo) 氏: [ネット上の向聴数計算アルゴリズムの知見に勝手に補足する](https://zenn.dev/zurukumo/articles/93ae2c381cbe6d)
- [KamichanR](https://github.com/KamichanR) 氏: [【麻雀】シャンテン数 高速計算アルゴリズム #C++ - Qiita](https://qiita.com/KamichanR/items/de08c48f92834c0d1f74)
- [Cryolite](https://github.com/Cryolite) 氏: [A Fast and Space-Efficient Algorithm for Calculating Deficient Numbers (a.k.a. Shanten Numbers).pdf](https://www.slideshare.net/slideshow/a-fast-and-space-efficient-algorithm-for-calculating-deficient-numbers-a-k-a-shanten-numbers-pdf/269706674)
  - 牌の組み合わせの効率的なハッシュ化の方法について紹介されています。
- あら氏: [あらの（一人）麻雀研究所](https://mahjong.ara.black/)
  - 何切る練習ソフト「[一人麻雀練習機](https://ara.moo.jp/mjhmr/)」を公開しており、仕組みについて紹介されています。
- [Apricot-S](https://github.com/Apricot-S) 氏: xiangting ([Rust](https://crates.io/crates/xiangting) / [Python](https://pypi.org/project/xiangting/))
  - Rust・Python から利用できる向聴数計算ライブラリを公開されています。

詳しくは **[麻雀プログラム関係のリンク集](https://github.com/nekobean/mahjong-cpp/wiki/%E9%BA%BB%E9%9B%80%E3%83%97%E3%83%AD%E3%82%B0%E3%83%A9%E3%83%A0%E9%96%A2%E4%BF%82%E3%81%AE%E3%83%AA%E3%83%B3%E3%82%AF%E9%9B%86)** にまとめています。

## Features

- [x] Shanten Number Calculation (向聴数計算)
- [x] Necessary Tile Calculation (有効牌計算)
- [x] Unnecessary Tile Calculation (不要牌計算)
- [x] Score Calculation (点数計算)
- [x] Expected Score Calculation (聴牌確率/和了確率/期待値計算)
- [x] English support

## Requirements

- C++17 (See [C++ compiler support - cppreference.com](https://en.cppreference.com/w/cpp/compiler_support))
- [Boost C++ Libraries](https://www.boost.org/) >= 1.66
- [CMake](https://cmake.org/) >= 3.5

## How to build

### Windows

- [CMake](https://cmake.org/download/)
- Visual Studio 2019 or 2022 or 2026

### Linux

Clone repogitory and build program.

```bash
git clone https://github.com/nekobean/mahjong-cpp.git
cd mahjong-cpp
mkdir build && cd build
# If you want the output to be in English, add the -DLANG_EN option (cmake .. -DLANG_EN)
cmake ..
make -j$(nproc)
make install
```

Run sample program.

```bash
cd install/bin
sample_create_hand
sample_expected_score_calculation
sample_necessary_tile_calculation
sample_score_calculation
sample_shanten_number_calculation
sample_unnecessary_tile_calculation
```

### Build on Docker container

Build and run container.

```bash
docker build . --tag mahjong-cpp
docker run -p 8002:50000 -d --name mahjong-cpp mahjong-cpp
```

Container accessible through http://127.0.0.1:8002

## Usage

- [Syanten Number Calculation (向聴数計算)](src/samples/sample_shanten_number_calculation.cpp)
- [Score Calculation (点数計算)](src/samples/sample_score_calculation.cpp)
- [Necessary Tile Calculation (有効牌計算)](src/samples/sample_necessary_tile_calculation.cpp)
- [Unnecessary Tile Selection (不要牌選択)](src/samples/sample_necessary_tile_calculation.cpp)
- [Expected Score Calculation (期待値計算)](src/samples/sample_expected_score_calculation.cpp)
- [Win Probability Simulation (牌構成別の和了確率)](src/samples/sample_win_probability_simulation.cpp) / [結果と再現手順](docs/win_probability_simulation.md)

### Set hand and melds

```cpp
#include <iostream>

#include "mahjong/mahjong.hpp"

int main(int argc, char *argv[])
{
    using namespace mahjong;

    // Create hand by mpsz notation.
    // 1m~9m: manzu, 0m: red5m
    // 1p~9p: pinzu, 0p: red5p
    // 1s~9s: souzu, 0s: red5s
    // 1z=East, 2z=South, 3z=West, 4z=North, 5z=White, 6z=Green, 7z=Red
    Hand hand1 = from_mpsz("222567345p333s22z");
    // Convert hand to mpsz notation string by to_string().
    std::cout << to_mpsz(hand1) << std::endl;

    // Create hand by list of tiles.
    Hand hand2 = from_array({Tile::Manzu2, Tile::Manzu2, Tile::Manzu2, Tile::Manzu5,
                             Tile::Manzu6, Tile::Manzu7, Tile::Pinzu3, Tile::Pinzu4,
                             Tile::Pinzu5, Tile::Souzu3, Tile::Souzu3, Tile::Souzu3,
                             Tile::South, Tile::South});
    std::cout << to_mpsz(hand2) << std::endl;

    // Create melds by specifying meld type and tiles.
    // MeldType::Pong      : pong (ポン)
    // MeldType::Chow      : chow (チー)
    // MeldType::ClosedKong: closed kong (暗槓)
    // MeldType::OpenKong  : open kong (明槓)
    // MeldType::AddedKong : added kong (加槓)
    std::vector<Meld> melds = {
        {MeldType::AddedKong, {Tile::East, Tile::East, Tile::East, Tile::East}},
        {MeldType::Pong, {Tile::Manzu1, Tile::Manzu1, Tile::Manzu1}},
    };

    for (const auto &meld : melds) {
        std::cout << to_string(meld) << " ";
    }
    std::cout << std::endl;
}
```

### Shanten number calculation

```cpp
#include <iostream>

#include "mahjong/mahjong.hpp"

int main(int argc, char *argv[])
{
    using namespace mahjong;

    // Create hand by mpsz notation or vector of tiles.
    Hand hand = from_mpsz("222567m34p33667s");
    // Hand hand = from_array({Tile::Manzu2, Tile::Manzu2, Tile::Manzu2, Tile::Manzu5,
    //                          Tile::Manzu6, Tile::Manzu7, Tile::Pinzu3, Tile::Pinzu4,
    //                          Tile::Souzu3, Tile::Souzu3, Tile::Souzu6, Tile::Souzu6,
    //                          Tile::Souzu7});
    // number of melds.
    int num_melds = 0;
    // Calculate minimum shanten number of regular hand, Seven Pairs and Thirteen Orphans.
    auto [shanten_type, shanten] =
        ShantenCalculator::calc(hand, num_melds, ShantenFlag::All);
    std::cout << "shanten type: ";
    for (int type : {ShantenFlag::Regular, ShantenFlag::SevenPairs,
                        ShantenFlag::ThirteenOrphans}) {
        if (shanten_type & type) {
            std::cout << ShantenFlag::Name.at(type) << " ";
        }
    }
    std::cout << std::endl;
    std::cout << "shanten: " << shanten << std::endl;
}
```

### Neccesary tile calculation

```cpp
#include <iostream>

#include "mahjong/mahjong.hpp"

int main(int argc, char *argv[])
{
    using namespace mahjong;

    // Create hand by mpsz notation or vector of tiles.
    Hand hand = from_mpsz("222567m34p33667s");
    // number of melds.
    int num_melds = 0;

    // Calculate necessary tiles.
    auto [shanten_type, shanten, tiles] =
        NecessaryTileCalculator::select(hand, num_melds, ShantenFlag::All);

    std::cout << "shanten: " << shanten << std::endl;
    for (auto tile : tiles) {
        std::cout << Tile::Name.at(tile) + " ";
    }
    std::cout << std::endl;
}
```

### Unnecessary tile calculation

```cpp
#include <iostream>

#include "mahjong/mahjong.hpp"

int main(int argc, char *argv[])
{
    using namespace mahjong;

    // Create hand by mpsz notation or vector of tiles.
    Hand hand = from_mpsz("222567m34p33667s1z");
    // number of melds.
    int num_melds = 0;

    // Calculate unnecessary tiles.
    auto [shanten_type, shanten, tiles] =
        UnnecessaryTileCalculator::select(hand, num_melds, ShantenFlag::All);

    std::cout << "shanten: " << shanten << std::endl;
    for (auto tile : tiles) {
        std::cout << Tile::Name.at(tile) + " ";
    }
    std::cout << std::endl;
}

```

### Score Calculation

```cpp
#include <iostream>

#include "mahjong/mahjong.hpp"

int main(int argc, char *argv[])
{
    using namespace mahjong;

    // Set round infomation.
    /////////////////////////////////////////////////////
    Round round;
    round.rules = RuleFlag::RedDora | RuleFlag::OpenTanyao;
    round.wind = Tile::East;
    round.kyoku = 1;
    round.honba = 0;
    round.kyotaku = 1;
    round.dora_indicators = {Tile::North};
    round.uradora_indicators = {Tile::Pinzu9};
    // If specifying dora, use set_dora().
    // round.set_dora({Tile::East}), round.set_uradora({Tile::Pinzu1});

    // Set player information
    Hand hand = from_mpsz("222567345p333s22z");
    Player player;
    player.hand = hand;
    player.melds = {};
    player.wind = Tile::East;
    const int win_tile = Tile::South;
    const int flag = WinFlag::Tsumo | WinFlag::Riichi;

    // Calculate score.
    const Result result = ScoreCalculator::calc(round, player, win_tile, flag);
    std::cout << to_string(result) << std::endl;
}
```

```output
[入力]
手牌: 222345567p333s22z
副露牌:
自風: 1z
自摸
[結果]
面子構成: [222p 暗刻子][345p 暗順子][567p 暗順子][333s 暗刻子][22z 暗対子]
待ち: 単騎待ち
役:
 門前清自摸和 1翻
 立直 1翻
40符2翻
和了者の獲得点数: 4900点, 子の支払い点数: 1300点
```

### Expected Score Calculation

```cpp
const auto [stats, searched] = ExpectedScoreCalculator::calc(config, round, player);
```

以下の出力は現行エンジンで再計算した固定手牌の例です。牌構成別の一人麻雀シミュレーション結果は[こちら](docs/win_probability_simulation.md)を参照してください。

```txt
=== Player ===
手牌: 026m1358p1345579s
副露牌:
自風: 1z

=== Necessary Tiles ===
2m type: 13, sum: 45, shanten: 3->3 tiles: 4m(4) 7m(4) 1p(3) 2p(4) 4p(4) 5p(3) 8p(3) 1s(3) 2s(4) 5s(2) 6s(4) 8s(4) 9s(3)
6m type: 25, sum: 86, shanten: 3->4 tiles: 1m(4) 2m(3) 3m(4) 4m(4) 5m(3) 6m(3) 7m(4) 1p(3) 2p(4) 3p(3) 4p(4) 5p(3) 6p(4) 7p(4) 8p(3) 9p(4) 1s(3) 2s(4) 3s(3) 4s(3) 5s(2) 6s(4) 7s(3) 8s(4) 9s(3)
1p type: 11, sum: 38, shanten: 3->3 tiles: 2m(3) 4m(4) 7m(4) 4p(4) 8p(3) 1s(3) 2s(4) 5s(2) 6s(4) 8s(4) 9s(3)
3p type: 23, sum: 80, shanten: 3->4 tiles: 1m(4) 2m(3) 3m(4) 4m(4) 7m(4) 1p(3) 2p(4) 3p(3) 4p(4) 5p(3) 6p(4) 7p(4) 8p(3) 9p(4) 1s(3) 2s(4) 3s(3) 4s(3) 5s(2) 6s(4) 7s(3) 8s(4) 9s(3)
5p type: 11, sum: 38, shanten: 3->3 tiles: 2m(3) 4m(4) 7m(4) 2p(4) 8p(3) 1s(3) 2s(4) 5s(2) 6s(4) 8s(4) 9s(3)
8p type: 13, sum: 45, shanten: 3->3 tiles: 2m(3) 4m(4) 7m(4) 1p(3) 2p(4) 4p(4) 5p(3) 1s(3) 2s(4) 5s(2) 6s(4) 8s(4) 9s(3)
1s type: 13, sum: 45, shanten: 3->3 tiles: 2m(3) 4m(4) 7m(4) 1p(3) 2p(4) 4p(4) 5p(3) 8p(3) 2s(4) 5s(2) 6s(4) 8s(4) 9s(3)
3s type: 22, sum: 77, shanten: 3->4 tiles: 1m(4) 2m(3) 3m(4) 4m(4) 7m(4) 1p(3) 2p(4) 3p(3) 4p(4) 5p(3) 6p(4) 7p(4) 8p(3) 9p(4) 1s(3) 2s(4) 3s(3) 4s(3) 5s(2) 6s(4) 8s(4) 9s(3)
4s type: 6, sum: 24, shanten: 3->3 tiles: 4m(4) 7m(4) 2p(4) 4p(4) 2s(4) 8s(4)
5s type: 10, sum: 35, shanten: 3->3 tiles: 2m(3) 4m(4) 7m(4) 1p(3) 2p(4) 4p(4) 5p(3) 8p(3) 1s(3) 8s(4)
7s type: 23, sum: 80, shanten: 3->4 tiles: 1m(4) 2m(3) 3m(4) 4m(4) 7m(4) 1p(3) 2p(4) 3p(3) 4p(4) 5p(3) 6p(4) 7p(4) 8p(3) 9p(4) 1s(3) 2s(4) 3s(3) 4s(3) 5s(2) 6s(4) 7s(3) 8s(4) 9s(3)
9s type: 10, sum: 35, shanten: 3->3 tiles: 2m(3) 4m(4) 7m(4) 1p(3) 2p(4) 4p(4) 5p(3) 8p(3) 1s(3) 6s(4)
0m type: 26, sum: 90, shanten: 3->4 tiles: 1m(4) 2m(3) 3m(4) 4m(4) 5m(3) 6m(3) 7m(4) 8m(4) 1p(3) 2p(4) 3p(3) 4p(4) 5p(3) 6p(4) 7p(4) 8p(3) 9p(4) 1s(3) 2s(4) 3s(3) 4s(3) 5s(2) 6s(4) 7s(3) 8s(4) 9s(3)

=== Tenpai Probability ===
turn      2m      6m      1p      3p      5p      8p      1s      3s      4s      5s      7s      9s      0m
   1  81.66%  68.96%  77.84%  70.18%  77.29%  81.64%  81.58%  63.23%  68.58%  76.99%  71.42%  77.71%  66.82%
   2  78.70%  65.11%  74.54%  66.29%  73.96%  78.67%  78.61%  58.92%  64.53%  73.63%  67.60%  74.41%  63.04%
   3  75.29%  60.88%  70.80%  61.99%  70.20%  75.26%  75.20%  54.24%  60.07%  69.84%  63.35%  70.66%  58.91%
   4  71.38%  56.25%  66.59%  57.26%  65.95%  71.36%  71.30%  49.21%  55.19%  65.57%  58.65%  66.43%  54.42%
   5  66.94%  51.20%  61.85%  52.09%  61.20%  66.91%  66.86%  43.88%  49.90%  60.79%  53.49%  61.68%  49.53%
   6  61.90%  45.75%  56.57%  46.50%  55.93%  61.86%  61.84%  38.28%  44.24%  55.49%  47.88%  56.40%  44.27%
   7  56.24%  39.91%  50.75%  40.50%  50.13%  56.19%  56.19%  32.48%  38.25%  49.66%  41.85%  50.57%  38.66%
   8  49.92%  33.78%  44.40%  34.19%  43.82%  49.87%  49.90%  26.61%  32.03%  43.32%  35.46%  44.22%  32.77%
   9  42.97%  27.46%  37.59%  27.70%  37.07%  42.92%  42.98%  20.81%  25.75%  36.57%  28.85%  37.40%  26.69%
  10  35.47%  21.18%  30.45%  21.26%  30.00%  35.44%  35.52%  15.29%  19.61%  29.50%  22.25%  30.22%  20.62%
  11  27.58%  15.13%  23.16%  15.09%  22.79%  27.57%  27.67%  10.31%  13.86%  22.30%  15.85%  22.90%  14.84%
  12  19.61%   9.59%  16.00%   9.46%  15.75%  19.64%  19.75%   6.13%   8.79%  15.28%   9.98%  15.73%   9.52%
  13  12.08%   4.93%   9.45%   4.78%   9.30%  12.12%  12.21%   2.91%   4.72%   8.91%   5.07%   9.18%   5.00%
  14   5.76%   1.61%   4.17%   1.51%   4.12%   5.78%   5.83%   0.85%   1.88%   3.85%   1.61%   3.95%   1.69%
  15   1.53%   0.00%   0.90%   0.00%   0.90%   1.53%   1.53%   0.00%   0.40%   0.78%   0.00%   0.78%   0.00%
  16   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%
  17   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%
  18   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%

=== Win Probability ===
turn      2m      6m      1p      3p      5p      8p      1s      3s      4s      5s      7s      9s      0m
   1  24.89%  16.38%  22.46%  18.16%  21.73%  24.79%  24.94%  14.95%  16.72%  21.76%  18.80%  22.67%  15.14%
   2  22.03%  14.11%  19.72%  15.68%  19.06%  21.95%  22.09%  12.73%  14.38%  19.08%  16.27%  19.92%  13.07%
   3  19.20%  11.94%  17.04%  13.29%  16.45%  19.13%  19.26%  10.61%  12.14%  16.45%  13.82%  17.20%  11.08%
   4  16.44%   9.87%  14.43%  11.02%  13.93%  16.37%  16.49%   8.64%  10.02%  13.90%  11.48%  14.57%   9.19%
   5  13.76%   7.95%  11.94%   8.89%  11.53%  13.71%  13.81%   6.83%   8.05%  11.47%   9.29%  12.05%   7.43%
   6  11.21%   6.19%   9.61%   6.94%   9.27%  11.17%  11.26%   5.21%   6.26%   9.19%   7.27%   9.68%   5.81%
   7   8.82%   4.63%   7.46%   5.20%   7.20%   8.80%   8.87%   3.80%   4.67%   7.11%   5.47%   7.50%   4.37%
   8   6.65%   3.29%   5.54%   3.69%   5.34%   6.64%   6.69%   2.61%   3.31%   5.25%   3.90%   5.56%   3.12%
   9   4.74%   2.18%   3.88%   2.45%   3.74%   4.74%   4.78%   1.67%   2.20%   3.65%   2.61%   3.87%   2.08%
  10   3.13%   1.32%   2.50%   1.48%   2.42%   3.13%   3.16%   0.96%   1.33%   2.34%   1.58%   2.49%   1.27%
  11   1.85%   0.69%   1.44%   0.77%   1.39%   1.85%   1.87%   0.48%   0.71%   1.33%   0.82%   1.41%   0.68%
  12   0.93%   0.28%   0.69%   0.31%   0.67%   0.93%   0.94%   0.18%   0.32%   0.63%   0.34%   0.67%   0.28%
  13   0.35%   0.07%   0.24%   0.08%   0.23%   0.35%   0.35%   0.04%   0.10%   0.21%   0.08%   0.22%   0.07%
  14   0.07%   0.00%   0.04%   0.00%   0.04%   0.07%   0.07%   0.00%   0.02%   0.03%   0.00%   0.03%   0.00%
  15   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%
  16   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%
  17   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%
  18   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%   0.00%

=== Expected Score ===
turn       2m       6m       1p       3p       5p       8p       1s       3s       4s       5s       7s       9s       0m
   1  2717.70  1591.40  2575.33  2013.65  2216.33  2699.44  2758.45  1525.66  1677.73  2188.83  2039.97  2575.11  1015.99
   2  2394.56  1354.50  2252.61  1731.93  1934.49  2377.99  2431.49  1292.81  1435.74  1910.94  1759.14  2252.82   867.65
   3  2077.13  1131.31  1938.10  1461.85  1660.80  2062.34  2110.09  1073.66  1205.88  1640.43  1489.24  1938.50   728.05
   4  1768.33   924.19  1635.06  1206.62  1398.06  1755.52  1797.36   870.38   990.31  1380.04  1233.17  1635.26   598.18
   5  1471.75   734.83  1347.01   969.03  1149.15  1461.13  1496.93   684.98   791.62  1133.01   994.00  1346.76   478.89
   6  1191.50   565.12  1077.87   752.46   917.28  1183.17  1212.71   519.79   612.17   902.84   775.10  1076.99   371.33
   7   931.93   416.94   831.97   560.30   706.02   925.82   949.21   377.07   454.23   693.16   579.81   830.28   276.40
   8   697.55   291.80   613.19   395.62   518.97   693.49   711.17   258.17   319.85   507.68   411.28   610.79   195.30
   9   493.08   190.08   425.33   260.17   359.54   490.58   503.28   163.77   210.46   349.78   272.19   422.36   128.85
  10   322.48   112.08   271.96   155.35   229.66   321.21   329.65    93.63   126.51   221.76   163.90   268.73    77.36
  11   188.83    57.15   154.86    80.43   130.51   188.38   193.54    46.07    66.89   125.05    85.28   151.80    40.48
  12    93.39    23.01    73.48    32.61    61.89    93.29    95.97    17.66    29.17    58.42    34.77    71.02    16.79
  13    34.63     5.64    25.29     7.96    21.40    34.63    35.62     4.01     9.18    19.57     8.52    23.69     4.29
  14     6.88     0.00     4.15     0.00     3.62     6.88     7.04     0.00     1.47     2.97     0.00     3.46     0.00
  15     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00
  16     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00
  17     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00
  18     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00     0.00
```
