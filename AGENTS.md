# AGENTS.md

本项目是 Windows C++14 控制台 RPG，包含农场经营、地图探索和回合制战斗。按任务查阅相关章节。角色数量、价格、容量和存档版本以当前源码为准。

## 项目导航

| 文件 | 负责内容 |
| --- | --- |
| `MainGame.cpp`、`module.*` | 启动与退出、主菜单、分类与商店入口、战斗回想菜单 |
| `setups.*` | 核心数据结构、帧缓冲、输入与通用菜单 |
| `things.*` | ID、技能回调、角色与物品目录、商店注册、地图和任务初始化 |
| `fight.*` | 战斗流程、选人、伤害与状态结算、战斗界面和日志 |
| `Growthpart.*` | 商店、编队、背包、图鉴、装备与任务菜单 |
| `gamemap.*` | 地图显示、移动、交互、传送与关卡挑战 |
| `savefile.*` | 存档格式、校验、读写与替换 |
| `platform.*`、`Animeach.*` | 终端绘制、音频和动画。无明确需求时保留 `platform.*` 原样 |

## 协作与码风

- 只检查或解释时保持文件原样。修改前查看工作区和调用点，保留用户已有改动，复用现有封装，避免无关重构和格式化。
- 需求清楚时直接完成。若触发顺序、叠加或致死规则等歧义会改变玩法，先说明具体场景并确认。
- 保持 UTF-8 和周围代码风格。新增源码注释、游戏内文案用英文。`#include` 后不加空格，如 `#include"setups.h"`、`#include<algorithm>`。
- 默认参数只在头文件声明中赋值，在 `.cpp` 对应定义处用注释标明，如 `bool manual/*=false*/`。
- `things.*` 中保留了大段旧版参考代码。搜索到同名定义时，先确认实际编译的是哪一段。

## 构建与验证

在仓库根目录用 TDM-GCC 构建整个项目。VS Code 选择“生成项目”，单独编译活动文件会缺少其他模块的定义。源文件清单可核对 [项目构建任务](.vscode/tasks.json)。

```powershell
g++.exe -std=c++14 -Wall MainGame.cpp setups.cpp platform.cpp things.cpp Animeach.cpp fight.cpp Growthpart.cpp module.cpp savefile.cpp gamemap.cpp -o MainGame.exe -lwinmm
```

- 命令兼容 Windows PowerShell，分步执行并检查 `$LASTEXITCODE`。对照改动前的警告，避免引入新警告。若找不到编译器，查看构建任务中的路径。
- 纯文档修改只核对内容与引用。修改代码后完整构建，改动数值时核对实际生效的初始化、回调和显示值。
- 修改战斗机制或技能逻辑时，编译并运行针对边界条件的断言测试。没有现成用例时可用临时测试程序。仅按用户明确要求运行大规模战斗模拟或胜率测试。
- `MainGame.exe` 被占用时改为输出到临时路径验证，并说明项目目录中的程序未更新。测试游戏或存读档时使用独立工作目录，避免退出自动保存覆盖用户的 `save.txt`。

## Git 与交付

- 默认保留工作区改动。用户说“暂存”时执行 `git add`，明确要求提交或推送时才执行对应操作。操作前检查暂存区，避免混入无关改动。
- 用户以 `v` 开头的版本号命名提交时，在原版本号前紧接 `CompleteVersion`，不加空格、不重复添加。普通命名提交沿用用户给出的标题。
- 遵守 `.gitignore`。`MainGame.exe` 和 `DungeonBalance.md` 只在本地更新，勿强制加入 Git。交付前单独核对这些文件，`git status` 不会列出它们。

## 按改动范围同步文档

- **技能文案**遵循 [技能描述规范](skillDescriptionRegulation.md) 的顺序、标点、绑定与独立状态句式及省略规则。核对 `things.cpp` 的字段、回调顺序、日志和英文 `descrip`。`printSkillHeader` 已生成的元数据无需重复。
- **战斗机制与状态显示**查阅 [战斗机制手册](GameMechanics.md)。手册只写玩家可感知的规则，函数名、结构体和回调细节留在源码中。机制或示例有变时同步相应章节。
- **角色、技能、装备、敌人、商店或关卡数值**有改动时同步本地 `DungeonBalance.md`。新增角色还要核对裸装属性、技能、职业简评及雇佣信息。若本地缺少该文件，说明未能同步的部分。
- **增删角色、装备、关卡或调整价格与奖励**时，同步核对 [README](README.md) 和本地平衡表中的统计、商店说明与预算。改到示例角色时搜索文档中引用该技能的地方。

## 模块约定

### 界面与菜单

- 用 `frameprintf` / `frameprintfColor` 组合整帧。自行绘制时先 `clearScreen()`，输出完成后、等待输入前调用一次 `drawframe()`。`showmenu`、`confirmmenu`、`waitforreturn` 已负责刷新。
- `pre` 会在每次重绘时执行。动态重建选项前先清空 `opts`，购买、发奖等操作放在确认回调里。`req` 在确认时检查条件并提示原因，`disabled` 让光标跳过选项。
- `showinventory` 先检查 `opts` 是否为空，再调用 `pre`。若选项完全由 `pre` 动态生成，使用 `showmenu` 并自行处理空列表。
- 沿用现有数值染色，保留地图编号与名称内数字的原色。新增状态时核对状态栏顺序和 `colorizeBattleLog` 词表。地图标题只显示地图名。

### 目录、商店与存档

- 新角色在 `things.h` 的 `CharacterId` 末尾追加。在 `things.cpp` 声明技能，依次检查 `Skills_Starting()`、`Characters_Starting()` 和 `Shop_Starting()`。可雇佣角色要有初始武器，并用 `cha(Id, price, slot)` 注册。
- 角色和武器商店共用槽位编号。给 `cha` / `wea` 选择双方都未占用的槽位。目录 ID 和商店槽位分别检查是否落在 `catalogCapacity` 范围内。
- 保持已写入存档的角色、武器、物品、任务和地图 ID 稳定。新增枚举项时留意末尾的计数标记。变更格式前检查 `saveVersion`、旧版读取分支、校验与写回逻辑。
- 地图以 `x` 为行、`y` 为列。农田、资源、关卡和传送点按地图 ID 与坐标存档。改布局时检查旧坐标对应的地块类型、遭遇顺序和 `gamemap.h` 中的容量。

### 技能与战斗结算

- `skillComponent` 按实际执行顺序排列。仅对有即时伤害的非全体敌方选人组件设置 `affectedbymock = true`。`SkillAllEnemies` 受迷彩阻挡，`SkillAllEnemiesIgnoreHide` 无视迷彩。
- 自写群攻循环时检查外层是否已调用 `beginBatch`。复用现有批次或成对调用 `beginBatch` / `endBatch`，避免嵌套。这对函数还会延迟阵亡施法者的技能回滚，确保同次群攻中庇护持续生效。
- **绑定状态**用 `addSkillStat_Skillonly`。仅 `inskill > 0` 时才登记回滚，瞬发技能误用会留下未撤回的属性。需要独立计时的效果用 `addSkillStat_Timeonly`。
- **独立状态**默认在目标方回合末递减。正面增益显式传 `vanishPriority = true`，在目标方回合初递减。凋零由引擎强制在回合初结算。永久状态用 `PERMANENT_TURNS`。
- `delayTick = true` 会跳过首次递减。本方回合内给己方施加减益时，看当前回合是否计入持续时间。自脆弱要覆盖接下来的敌方行动时跳过本回合末递减，自晕已使角色失去本回合行动时则照常计时。
- **结束回调**在绑定效果撤回前执行。自然到期或阵亡调用 `effectvanish`。手动关闭优先调用 `effectManualVanish`，未定义时回退到 `effectvanish`。
- `tickSide` 先扣凋零，再统一执行到期回调，随后统一撤回绑定效果，最后递减原有的回合初独立状态。删除 `independentStatList` 条目时维护 `activeTickIndepCount`，避免新效果被算入 `origCount` 而提前递减。

### 数值实现

- 即时技能伤害按需传入 `skill::defpierce` / `respierce`，持续穿透加在 `char_bat` 对应字段。攻击力或防御力“提升至”或“降低至”用独立乘区 `atkrate` / `defrate`，百分比增减用 `upatk_rate` / `updef_rate`。`splashMainrate` 仅在 `splashrange > 0` 时生效。
- `accompanyDamage` 绑定于施法者，按来源的面板攻击和穿透计算。只对伤害型普攻触发，含全体和溅射，按每个受击目标应用 `maxCombo`。查询绑定对象用 `activeAccompanyTargetsOf`。
- 整数百分比先乘后除，避免小数近似导致向下取整偏差，必要时用宽整数防止溢出。生命上限增减经 `applyStatDelta` 按比例同步当前生命。技能自损用 `max(1, hp - cost)`。

## 交付前检查

核对差异与用户要求，确认相关文档和本地产物已同步。说明实际完成的验证、未验证的部分及 Git 操作结果。
