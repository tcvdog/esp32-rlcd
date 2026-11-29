# 仓库分层与归类方案

## 现状

```text
game_proto        204 个受控文件，ESP-IDF 工程
docs              152 个文件，111 张 PNG
firmware          40 个文件，约 61 MB
tools             11 个脚本
根目录            13 个 Python/Shell 脚本 + 8 个实验/语音目录
```

主要问题：

1. `game_proto` 是历史名称，和“学习设备”定位不一致。
2. `game_proto/main` 混合了运行时代码、生成字库、题库数组、第三方库和 392 KB 的 `main.cpp`。
3. `firmware/` 累积了 10 个实验固件，二进制占 Git 体积。
4. `docs/flashcards` 同时放设计文档、截图、题库、审计报告。
5. 根目录混放部署脚本、语音实验、物理实验、摇杆实验和临时音频。
6. 题库源文件（CSV/Markdown）和生成后的 C++ 头文件没有分层。
7. `main`、实验分支、历史固件没有清晰的发布层。

## 目标结构

```text
esp32-rlcd/
├─ README.md
├─ VERSION
├─ app/                      # 原 game_proto，ESP-IDF 工程
│  ├─ CMakeLists.txt
│  ├─ sdkconfig
│  ├─ partitions.csv
│  ├─ main/
│  │  ├─ app/                # 启动、模式、主菜单
│  │  ├─ ui/                 # 顶栏、卡片、键位、主题
│  │  ├─ cloze/              # 古诗文背诵
│  │  ├─ english/            # 英语语法/单词
│  │  ├─ audio/              # MP3/FLAC/录音
│  │  ├─ physics/            # 物理实验
│  │  ├─ network/            # OTA、HTTP、SD
│  │  ├─ generated/          # 生成 C++ 头文件
│  │  └─ vendor/             # stb/minimp3/dr_flac/GIF
│  └─ components/
├─ content/                  # 唯一内容源
│  ├─ cloze/
│  │  ├─ catalog.csv
│  │  ├─ texts/
│  │  └─ masks/
│  ├─ english/
│  │  ├─ grammar-100.csv
│  │  ├─ coverage-325.csv
│  │  └─ translations/
│  ├─ flashcards/
│  │  ├─ ket/
│  │  ├─ pet/
│  │  ├─ math/
│  │  └─ physics/
│  └─ schema/
├─ tools/
│  ├─ content/               # 生成、校验、覆盖率
│  ├─ audio/                 # TTS、转写、上传
│  └─ release/               # OTA、打包、版本
├─ docs/
│  ├─ product/               # 产品定位、用户、范围
│  ├─ architecture/          # 本文件、模块边界
│  ├─ content/               # 题库、教材、语法覆盖
│  ├─ ui/                    # 界面规范、截图
│  ├─ qa/                    # 验收记录、回归
│  └─ archive/               # 旧游戏、旧实验
├─ releases/
│  ├─ current/               # 当前 OTA 固件
│  └─ history/               # 历史稳定版
├─ lab/
│  ├─ physics/
│  ├─ action/
│  ├─ joystick/
│  └─ voice/
└─ scripts/
   ├─ setup_idf.sh
   ├─ build.sh
   ├─ ota_upload.sh
   ├─ flash.sh
   └─ check_board.sh
```

## 分层原则

```text
内容源        content/       CSV、Markdown、教材原始数据
生成产物      app/main/generated/   .h 数组、字库
运行时代码    app/main/      UI、业务、驱动
实验代码      lab/           不进入正式固件
发布产物      releases/      只保留当前和稳定版
文档          docs/          按用途，不按文件类型
```

## 当前到目标映射

| 当前 | 目标 |
|---|---|
| `game_proto/` | `app/` |
| `game_proto/main/*.cpp` | `app/main/{app,ui,cloze,english,audio,physics,network}/` |
| `game_proto/main/*_font*.h` | `app/main/generated/` |
| `game_proto/main/{poem,chushi,word,english_grammar}_cards.h` | `app/main/generated/` |
| `game_proto/main/{stb_image,minimp3,dr_flac,AnimatedGIF}*` | `app/main/vendor/` |
| `docs/flashcards/` | `docs/content/cloze/` + `docs/qa/screenshots/` |
| `docs/english/` | `docs/content/english/` |
| `docs/ui/` | `docs/ui/` |
| `docs/game/` | `docs/archive/game/` |
| `docs/wuli/` | `docs/content/physics/` |
| `firmware/` | `releases/current/` + `releases/history/` |
| `action_lab/`, `physics_lab/`, `joystick_test/`, `voice_*` | `lab/` |
| 根目录脚本 | `scripts/` |
| `PROJECT_STATE.md` | `docs/product/status.md` |

## 迁移顺序

### Phase 0：备份
```text
git tag pre-reorg-v0.74.1
git switch -c reorg/layered-structure
```

### Phase 1：低风险搬迁
```text
firmware/ -> releases/
根目录 lab 目录 -> lab/
根目录脚本 -> scripts/
```

### Phase 2：文档归类
```text
docs/flashcards -> docs/content/cloze + docs/qa/screenshots
docs/english -> docs/content/english
docs/game -> docs/archive/game
```

### Phase 3：内容与生成分离
```text
CSV/Markdown -> content/
生成头文件 -> app/main/generated/
更新 CMake include 路径与生成脚本
```

### Phase 4：拆 main.cpp
```text
main.cpp
  -> ui_theme
  -> cloze_*
  -> english_*
  -> audio_*
  -> physics_*
  -> network_*
  -> app_main
```

### Phase 5：重命名工程
```text
game_proto -> app
更新 setup_idf.sh、ota_upload.sh、README、CI
```

## 风险

```text
ESP-IDF 的 CMake/包含路径
sdkconfig 路径
OTA 脚本中的 build 路径
文档内相对链接
Git 历史与二进制体积
```

## 建议

先做 Phase 1 和 Phase 2，不动 `game_proto` 和构建链；  
Phase 3 之后再改工程名。每阶段单独提交、单独构建、单独 OTA 验证。
