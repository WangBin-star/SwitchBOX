# SwitchBOX

当前版本 / Current version: `1.4.1`

## 1.4.1 更新 / Release Notes

- 字幕选择器现在会同时显示视频内嵌字幕和视频同文件夹中的外部字幕候选；目录路径按大小写精确匹配。<br>
  The subtitle selector includes embedded tracks and external subtitle candidates from the video's folder; directory paths are matched case-sensitively.
- 同目录支持格式字幕超过 3 个时，会按视频主文件名和语言或版本后缀甄别外部字幕，例如 `movie.srt`、`movie.zh.srt`、`movie.en-US.ass`。<br>
  When the folder contains more than 3 supported subtitle files, external subtitles are filtered by the video's base name and language or version suffix, such as `movie.srt`, `movie.zh.srt`, or `movie.en-US.ass`.
- 基础设置增加 SMB / WebDAV 文件首次加载等待时间，默认值为 30 秒，用于网络较慢或清晰度较高的视频。<br>
  Basic settings now include a 30-second default initial-load wait for SMB / WebDAV files, helping slower networks and higher-resolution videos.
- 播放器增加全局亮度调节：左摇杆上下或屏幕左半边上下滑动调整亮度，右摇杆上下或屏幕右半边上下滑动调整音量；亮度范围为 `-50` 到 `+50`，默认 `0`。<br>
  Added global player brightness control: use Left Stick up/down or vertical swipes on the left half for brightness, and Right Stick up/down or swipes on the right half for volume. Brightness ranges from `-50` to `+50`, with `0` as the default.
- 调节亮度时会在画面左侧显示对应悬浮条，音量悬浮条显示在右侧。<br>
  Brightness adjustments show an indicator on the left side of the video; the volume indicator remains on the right.
- 修复长时间休眠后 SMB 播放连接失效的问题；重新播放前会先确认旧播放器会话已停止，再重建 SMB 挂载。<br>
  Fixed stale SMB playback connections after long sleep; before reopening playback, SwitchBOX waits for the previous player session to stop, then remounts SMB.
- 修复 SMB 文件句柄使用未构造的 C++ 字符串导致打开视频时闪退的问题。<br>
  Fixed SMB video crashes caused by using an unconstructed C++ string in the file-handle buffer.

## 1.3.1 更新 / Release Notes

- 修复 Switch 连接电视时视频画面使用逻辑分辨率复制、导致未铺满物理输出的问题。<br>
  Fixed video rendering on TV output using logical dimensions instead of the physical framebuffer, which could leave the video smaller than the controls.
- 播放器文档补充了电视输出尺寸和视频源宽高比说明。<br>
  Documented TV output sizing and source-video aspect-ratio behavior in the player guide.

## 本项目的目的 / Project Goal

让 `Nintendo Switch` 像机顶盒一样使用，当前聚焦三类核心能力。  
SwitchBOX turns `Nintendo Switch` into a set-top-box-style media app, focused on three core capabilities today.

- 播放 `SMB` 共享中的视频文件。  
  Play video files from `SMB` shares.
- 播放 `WebDAV` 目录中的媒体文件。  
  Play media files from `WebDAV` directories.
- 播放 `IPTV` 播放列表中的频道与节目。  
  Play channels and programs from `IPTV` playlists.

注意 / Notes:

- 建议在 `Atmosphere emuMMC / 虚拟系统` 环境中使用，当前开发与验证都围绕该场景进行。  
  Use it in an `Atmosphere emuMMC / virtual system` environment; current development and validation are centered on that setup.
- 如遇问题，可在 issue 反馈，也可以加 QQ 群：`1022585620` 找群主。  
  If you run into issues, open an issue or join the QQ group: `1022585620`.
- 仓库已移除未使用的占位页与 Borealis 演示资源，当前仅保留 Switch 版本运行所需内容。  
  Unused placeholder pages and Borealis demo assets have been removed. The repo now keeps only what the current Switch build needs.

![QQ群二维码](resources/img/qq_group_qr.jpg)

## 参考项目 & 感谢 / References & Thanks

IPTV 方向参考 / IPTV reference:

- `TsVitch`
- https://github.com/giovannimirulla/TsVitch

SMB、本地媒体与流式播放参考 / SMB, local media, and streaming playback reference:

- `nxmp`
- https://github.com/proconsule/nxmp

UI 框架 / UI framework:

- `Borealis`
- https://github.com/natinusala/borealis

## 软件操作说明 / Operation Guide

本章节说明当前版本可直接使用的主要操作，重点覆盖播放器交互。  
This section describes the main controls available in the current version, with emphasis on player interaction.

### 主页 / Home

- 左右切换卡片，`A` 进入当前卡片。  
  Move left or right between cards, and press `A` to enter the current card.
- 开启触控后，也可以直接点击主页卡片进入。  
  When touch is enabled, you can also tap a Home card directly.
- `+` 打开设置页。  
  Press `+` to open Settings.
- `B` 请求退出软件，会弹出确认框。  
  Press `B` to request app exit with a confirmation dialog.

### 播放历史 / Playback History

- `A` 打开当前历史条目对应的内容。  
  `A`: open the content referenced by the current history item.
- 对启用历史记录的来源，历史条目会同时携带断点信息；重新打开时会自动续播。  
  For sources with history enabled, history entries also carry resume data and reopen from the saved position automatically.
- `X` 删除当前历史条目，并弹出确认框。  
  `X`: delete the current history item with confirmation.
- `+` 清空全部播放历史，并弹出确认框。  
  `+`: clear all playback history with confirmation.

### 设置页 / Settings

- 左侧切换页面，右侧编辑当前页面内容。  
  Use the left side to switch pages and the right side to edit the current page.
- `A` 进入字段、打开下拉或触发当前条目。  
  `A`: enter a field, open a dropdown, or trigger the current entry.
- `+` 保存当前修改并返回主页。  
  `+`: save current changes and return to Home.
- `B` 退出设置；如果有未保存修改，会弹出“取消 / 确定”确认框，默认焦点在“取消”。  
  `B`: leave Settings; if there are unsaved changes, a `Cancel / Confirm` dialog appears with default focus on `Cancel`.
- 基础设置中可直接控制语言、触控、播放器手势和硬件解码；硬件解码项下方可调整 SMB / WebDAV 网络文件的首次加载等待时间，默认 30 秒。<br>
  General settings directly control language, touch input, player gestures, and hardware decoding. The SMB / WebDAV initial file-load wait appears below hardware decoding and defaults to 30 seconds.
- 在 `IPTV / SMB / WebDAV` 源列表中，`Y` 可快速切换当前源是否显示在主页。  
  In `IPTV / SMB / WebDAV` source lists, `Y` quickly toggles whether the current source is shown on Home.
- 在 `IPTV / SMB / WebDAV` 源列表中，`X` 删除当前源，并弹出确认框。  
  In `IPTV / SMB / WebDAV` source lists, `X` deletes the current source with confirmation.

### SMB 浏览页 / SMB Browser

- `A` 进入文件夹或播放当前文件。  
  `A`: enter a folder or play the current file.
- `B` 返回上一级，或退出当前 SMB 浏览页。  
  `B`: go to the parent directory, or leave the current SMB browser.
- 从子目录返回上一层时，焦点会回到刚刚退出的子目录项。  
  When returning from a child directory, focus goes back to the directory item you just left.
- `X` 删除当前焦点条目，并弹出确认框。  
  `X`: delete the focused item with confirmation.
- `Y` 直接返回主页。  
  `Y`: return directly to Home.
- 从长时间休眠恢复后，如果 SMB 播放连接超时，可返回主页并重新打开 SMB 卡片；再次播放时会等待旧播放器会话停止后再重建连接。<br>
  After a long sleep, if SMB playback times out, return Home and reopen the SMB card. The next playback waits for the previous player session to stop before reconnecting.

### WebDAV 浏览页 / WebDAV Browser

- `A` 进入文件夹或播放当前文件。  
  `A`: enter a folder or play the current file.
- `B` 返回上一级，或退出当前 WebDAV 浏览页。  
  `B`: go to the parent directory, or leave the current WebDAV browser.
- 从子目录返回上一层时，焦点会回到刚刚退出的子目录项。  
  When returning from a child directory, focus goes back to the directory item you just left.
- `X` 删除当前焦点条目，并弹出确认框。  
  `X`: delete the focused item with confirmation.
- `Y` 直接返回主页。  
  `Y`: return directly to Home.

### IPTV 浏览页 / IPTV Browser

- 左侧为分组列表，右侧为当前分组下的频道列表。  
  The left pane shows groups, and the right pane shows channels in the current group.
- 默认焦点在“收藏”分组。  
  Default focus starts on the `Favorites` group.
- 左右在分组区和频道区之间切换，上下在当前区域内移动焦点。  
  Left and right switch between group and channel panes; up and down move within the current pane.
- `A` 选中分组，或播放当前频道。  
  `A`: select a group, or play the current channel.
- `X` 收藏或取消收藏当前频道。  
  `X`: favorite or unfavorite the current channel.
- `B` 或 `Y` 返回主页；如果列表已经加载完成，会弹出确认框，默认焦点在“取消”。  
  `B` or `Y`: return to Home; once the playlist has loaded, a confirmation dialog appears with default focus on `Cancel`.

### 播放器 / Player

![SwitchBOX 播放器按键操作图 / SwitchBOX Player Control Diagram](resources/img/player-controls.png)

基础操作 / Basic controls:

- `A`：播放 / 暂停。  
  `A`: play / pause.
- `B`：退出播放器，回到来源页面。  
  `B`: exit the player and return to the source page.
- 对启用历史记录且可 seek 的点播内容，播放器会自动断点续播；直播、无总时长内容或禁用历史的来源不会续播。  
  For seekable on-demand content with history enabled, the player automatically resumes from the saved position; live streams, durationless content, or sources with history disabled do not resume.
- `X`：对 `SMB / WebDAV` 文件有效；确认后先退出播放器，再删除文件并返回列表。  
  `X`: valid for `SMB / WebDAV` files; after confirmation, exit the player, delete the file, and return to the list.
- `上 / 下`：调整音量。  
  `Up / Down`: adjust volume.
- 左摇杆上下：调整视频亮度，范围为 `-50` 到 `+50`，`0` 为原始亮度；右摇杆上下：调整音量。打开浮窗或底部控制栏后，摇杆上下继续保留原有菜单导航。<br>
  Left stick up/down adjusts video brightness from `-50` to `+50`, with `0` as the original value. Right stick up/down adjusts volume. Their adjustment indicators appear on the left and right sides respectively. When an overlay or the bottom controls are open, stick navigation keeps its existing behavior.

跳转与倍速 / Seeking and speed:

- `L`：短退。  
  `L`: short backward seek.
- `R`：短进。  
  `R`: short forward seek.
- `ZL`：长退。  
  `ZL`: long backward seek.
- `ZR`：长进。  
  `ZR`: long forward seek.
- `Y`：点按切换倍速开 / 关；长按临时倍速；若点按倍速已开启，再长按会按“相加”方式再叠加一次同值倍速。  
  `Y`: tap to toggle speed mode; hold for temporary speed-up; if sticky speed is already on, holding `Y` adds one more same-speed step additively.
- `R + 左/右`：连续短退 / 连续短进。  
  `R + Left/Right`: continuous short backward / forward seek.
- `ZR + 左/右`：连续长退 / 连续长进。  
  `ZR + Left/Right`: continuous long backward / forward seek.

浮窗与面板 / Overlays and panels:

- `十字键左 / 左摇杆左 / 右摇杆左`：打开或关闭左侧列表浮窗。  
  `D-Pad Left / Left Stick Left / Right Stick Left`: open or close the left-side list overlay.
- 文件型来源左侧浮窗每次打开都会从当前正在播放的文件定位。  
  The file-source left overlay always reopens at the file currently being played.
- `+`：打开或关闭底部进度控制面板。  
  `+`: open or close the bottom progress control panel.
- 底部面板当前支持旋转、长短跳转、播放暂停、音轨、字幕、音量与传输速率显示。  
  The bottom panel currently supports rotation, long/short seek, play/pause, audio track, subtitle, volume, and transfer-speed display.
- 字幕选择会同时包含视频内嵌字幕和视频同文件夹中的外部字幕，目录路径按大小写精确匹配。同目录支持格式字幕文件不超过 3 个时会全部列出，不按文件名筛选；超过 3 个时，仅列出以视频主文件名开头、并用点号、下划线或短横线连接语言或版本后缀的字幕，例如 `movie.srt`、`movie.zh.srt`、`movie.en-US.ass`。<br>
  The subtitle selector includes embedded tracks and external subtitle files from the video's folder, with case-sensitive directory matching. If that folder has 3 or fewer supported subtitle files, all are listed regardless of filename. When there are more than 3, only files starting with the video's base name and using a dot, underscore, or hyphen before a language or version suffix are listed, such as `movie.srt`, `movie.zh.srt`, or `movie.en-US.ass`.

触控操作 / Touch controls:

- 前提：设置中启用 `触控`，并按需启用 `播放器手势`。  
  Prerequisite: enable `Touch Controls`, and enable `Player Gestures` when needed.
- 双击屏幕：暂停当前播放。  
  Double-tap the screen: pause current playback.
- 横向滑动：按比例快进 / 快退，并自动打开底部进度面板。  
  Horizontal swipe: proportional seek and automatically open the bottom panel.
- 屏幕左半边纵向滑动：调整视频亮度；右半边纵向滑动：调整音量。  
  Vertical swipe on the left half adjusts video brightness; vertical swipe on the right half adjusts volume. The corresponding indicator appears on the same side.
- 点击进度条：直接定位播放进度。  
  Tap the progress bar: jump to the target position.
- 暂停时点击屏幕中央图标：恢复播放。  
  When paused, tap the center icon on screen to resume playback.

显示与缩放 / Display scaling:

- 连接电视时，界面使用固定的逻辑布局尺寸，视频渲染使用电视的实际 framebuffer 分辨率；两者会分别处理，因此控制栏和视频应覆盖同一个输出区域。<br>
  When connected to a TV, the UI uses a fixed logical layout size while video rendering uses the display's physical framebuffer resolution, so the controls and video cover the same output area.
- 视频源自身的宽高比会被保留。4:3 视频或文件中已经带黑边时，画面仍可能出现左右或上下黑边，这属于源视频比例行为。<br>
  The source video's aspect ratio is preserved. 4:3 videos or files that already contain letterboxing may still show black bars; this is expected source-video behavior.

## 捐赠 & 打赏 / Donation

如果这个项目对你有帮助，并且你愿意支持后续开发，可以考虑打赏，感谢。  
If this project helps you and you want to support future development, donations are appreciated.

**PayPal:**  `star_ujn@qq.com`

![捐赠二维码](resources/img/donation_qr.png)

## 未来计划支持 / Planned Support

- `FTP`
- 更多 IPTV 源兼容性与稳定性优化。  
  More IPTV source compatibility and stability improvements.
