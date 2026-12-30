<p align="center"><img width="500" alt="aonyx" src="https://github.com/user-attachments/assets/e21c3aca-1986-4940-abc4-d462d443eabb" /></p>

<div align="center">
<a href="https://github.com/aonyx-web/aonyx/blob/main/LICENCE"><img src="https://img.shields.io/badge/license-MIT-4aaa4a"></a>
</div>

<p align="center"><a href="../README.md">English</a> | 日本語</p>

**aonyx** は新時代のC++用Webフレームワークです！！

## 動作要件
- C++23（CI: GCC 15 / 16、Clang 22）
- CMake 3.23以上
- Boost（Asio、Beast、URL）
- OpenSSL
- nlohmann/json

> **ステータス:** aonyxは実験段階（0.1.x）です。APIはマイナーバージョン間で
> 変更される場合があります。サーバーはHTTP/1.1のみ対応のため、TLS終端には
> リバースプロキシを前段に置いてください。

## 特徴
- **ルーティング**: GET/HEAD/POST/PUT/PATCH/DELETE/OPTIONS、型付きパス
  パラメータ（`/users/{id}`）、ミドルウェア、静的ファイル配信。
- **JSON**: JSONのサポート。
- **HTML DOM**: エスケープ付きのHTML DOMサポート。
- **並行処理**: リクエストタイムアウトとヘッダー/ボディサイズ上限を備えた
  マルチスレッドサーバー。
- **クライアント**: 証明書検証とホスト名検証付きのHTTP/HTTPSリクエスト。
- **CSS**: CSSプロパティとスタイルシートを構築するためのC++オブジェクト。
  単位リテラル（`10_px`、`1.5_rem`、`100_per`、`0.2_s`）と`calc()`演算
  （`100_per - 2_rem`）に対応。

ライブラリは`aonyx::http`、`aonyx::dom`、`aonyx::css`、`aonyx::util`の
CMakeターゲットに分割されています。必要なものだけリンクするか、
すべて入りの`aonyx::aonyx`を使ってください。

## ビルド & インストール

```bash
git clone https://github.com/aonyx-web/aonyx.git
cd aonyx
mkdir build
cd build
cmake ..
cmake --build .
sudo cmake --install .
```

一部のコンポーネントだけをインストールするには`--component`を指定します。
必要なコンポーネントは自動ではインストールされないため、あわせて指定してください。

```bash
sudo cmake --install . --component aonyx_package
sudo cmake --install . --component aonyx_util
sudo cmake --install . --component aonyx_css
```

| インストールコンポーネント | CMakeターゲット | 必要なもの |
| --- | --- | --- |
| `aonyx_package` | (なし。CMakeパッケージファイル) | |
| `aonyx_util` | `aonyx::util` | `aonyx_package` |
| `aonyx_css` | `aonyx::css` | `aonyx_package`、`aonyx_util` |
| `aonyx_dom` | `aonyx::dom` | `aonyx_package`、`aonyx_util`、`aonyx_css` |
| `aonyx_http` | `aonyx::http` | `aonyx_package`、Boost、OpenSSL |
| `aonyx_aonyx` | `aonyx::aonyx` | 上記すべて、nlohmann/json |

## CMakeプロジェクトへの統合方法

### `find_package` を使う場合 (aonyx インストール後)

```cmake
find_package(aonyx REQUIRED)

target_link_libraries(your_target PRIVATE aonyx::aonyx)
```

`COMPONENTS`を指定すると、そのコンポーネントの依存ライブラリだけが検索されます。
たとえば、次の例ではBoostとOpenSSLは不要です。

```cmake
find_package(aonyx REQUIRED COMPONENTS css)

target_link_libraries(your_target PRIVATE aonyx::css)
```

`COMPONENTS`を省略すると、インストール済みのすべてのコンポーネントが読み込まれます。

### `add_subdirectory` を使う場合 (FetchContent / サブモジュール)

```cmake
include(FetchContent)
FetchContent_Declare(
    aonyx
    GIT_REPOSITORY https://github.com/aonyx-web/aonyx.git
    GIT_TAG main
)
set(AONYX_BUILD_EXAMPLES OFF)
set(AONYX_INSTALL OFF)
FetchContent_MakeAvailable(aonyx)

target_link_libraries(your_target PRIVATE aonyx::aonyx)
```

## Special Thanks
以下の方々のご協力に深く感謝いたします。

<table>
  <tr>
    <td width="80" align="center">
      <a href="https://github.com/yaito3014">
        <img
          src="https://avatars.githubusercontent.com/u/29890657?v=4"
          width="50"
          alt="yaito3014"
        ><br>
        <sub>yaito3014</sub>
      </a>
    </td>
  </tr>
</table>
