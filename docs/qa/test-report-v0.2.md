# Test Report — v0.2

- **QA Owner:** Hoàng Thanh Duy
- **Date:** 2026-11-21
- **Branch / Commit tested:** `feat/classic-gameplay`
- **Environment:** Windows Terminal (Windows 11) / CMD (80x25), C++ (g++ / MSVC)

---

## 1. Build & Run Status (v0.2)

- **Compile status:** Thành công 
- **Runtime status:** Game khởi chạy ổn định, không crash khi vào màn hình chơi.
- **Summary:** Đã hoạt động các tính năng cơ bản.

---

## 2. Pre-merge Checklist

| #   | Test Case                                                                                             |  Status  | Notes & Evidence / Description                                                                                                               |
| :-- | :---------------------------------------------------------------------------------------------------- | :------: | :------------------------------------------------------------------------------------------------------------------------------------------- |
| 1   | The game launches and reaches the play screen.                                                        | **PASS** | Vào thẳng menu/màn hình chơi mượt, không giật lag. <br><img src="..\images/v0.2/1-launch-game.png" width="250" />                            |
| 2   | Pieces fall, move left and right, and rotate correctly.                                               | **PASS** | Các khối rơi, di chuyển trái/phải và xoay đúng trục. ([Xem Ảnh #1](#ảnh-1-màn-hình-chơi-chính-ở-kích-thước-80x25)).                          |
| 3   | Line clears and scoring are correct.                                                                  | **PASS** | Xóa 1–4 hàng cộng đúng điểm, các khối phía trên rơi xuống khớp. ([Xem Ảnh #1](#ảnh-1-màn-hình-chơi-chính-ở-kích-thước-80x25)).               |
| 4   | Speed increases when the level goes up.                                                               | **PASS** | Tốc độ rơi tăng rõ rệt khi qua level mới. ([Xem Ảnh #1](#ảnh-1-màn-hình-chơi-chính-ở-kích-thước-80x25)).                                     |
| 5   | Game over triggers at the top and restart works.                                                      | **PASS** | Chạm đỉnh báo Game Over, bấm phím restart reset lại điểm và bảng chơi. <br><img src="..\images/v0.2/3-gameover-restart.png" width="250" />   |
| 6   | The ghost piece shows where the falling piece will land and moves with it.                            | **PASS** | Không có ghost piece bị lệch khi xoay khối chữ I sát mép phải. ([Xem Ảnh #1](#ảnh-1-màn-hình-chơi-chính-ở-kích-thước-80x25)).                |
| 7   | Colors, block shading and rounded frames look right (no broken characters, nothing cut off at 80x25). | **PASS** | Khung bo góc hiển thị đủ ký tự UTF-8, không bị tràn khung ở kích thước 80x25. ([Xem Ảnh #1](#ảnh-1-màn-hình-chơi-chính-ở-kích-thước-80x25)). |
| 8   | No new issues in unrelated areas.                                                                     | **PASS** | Trống.                                                                                                                                       |

---

### Ảnh #1: Màn hình chơi chính ở kích thước 80x25
*(Chứng minh cho TC #1, TC #6 và TC #7)*
<img src="..\images\v0.2\2-play-screen-80x25.png" width="550" />

---

## 4. Merge Decision

- [ x ] **APPROVED** — Đủ điều kiện merge vào `main`.
