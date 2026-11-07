# Quy trình Git và đóng góp code

Mục tiêu: `main` luôn chạy được, mọi thay đổi đều được xem lại, lịch sử commit dễ đọc.

## 1. Nhánh

| Nhánh | Vai trò | Ai được gộp vào |
| --- | --- | --- |
| `main` | Bản ổn định, dùng để nộp và demo | Nhóm trưởng, gộp từ `develop` |
| `develop` | Nơi gộp code của cả nhóm | Qua Pull Request đã được duyệt |
| `feat/...`, `fix/...`, `docs/...`, `refactor/...`, `art/...` | Nhánh ngắn cho từng việc | Người làm việc đó |

**Không push thẳng lên `main` hoặc `develop`.**

Đặt tên nhánh: `loại/mô-tả-ngắn`, chữ thường, nối bằng gạch ngang. Ví dụ: `feat/khoi-bom`, `fix/xoay-sat-tuong`, `art/menu-chinh`.

## 2. Làm một việc từ đầu đến cuối

```bash
git checkout develop
git pull                          # lấy code mới nhất
git checkout -b feat/khoi-bom     # tạo nhánh cho việc của mình
# ... làm việc, chạy thử ...
git add .
git commit -m "feat: thêm khối bom nổ 3x3"
git push -u origin feat/khoi-bom  # rồi mở Pull Request vào develop trên GitHub
```

Trước khi mở Pull Request, cập nhật nhánh với `develop` mới nhất:

```bash
git checkout develop && git pull
git checkout feat/khoi-bom && git merge develop
```

## 3. Ghi chú commit (Conventional Commits)

Mẫu: `loại: mô tả ngắn bằng tiếng Việt`

| Loại | Dùng khi |
| --- | --- |
| `feat` | Thêm tính năng |
| `fix` | Sửa lỗi |
| `art` | Thêm hoặc sửa hình ảnh, âm thanh |
| `docs` | Sửa tài liệu |
| `refactor` | Viết lại code, không đổi cách chơi |
| `test` | Thêm hoặc sửa kiểm thử |
| `chore` | Việc lặt vặt: cấu hình, dọn file |

Ví dụ: `fix: khối I không xoay được khi sát tường phải`.

## 4. Pull Request

1. Mở PR vào `develop`, điền đủ mẫu (làm gì, cách kiểm tra, ảnh chụp nếu đổi giao diện).
2. Gắn việc tương ứng trên Notion.
3. **Thanh Duy (QA)** chạy thử nhánh và ghi kết quả vào PR.
4. **Đông Dương** duyệt code. Cần ít nhất 1 người duyệt.
5. Gộp bằng **Squash and merge**, rồi xoá nhánh.

Một PR chỉ làm một việc. PR nhỏ được duyệt nhanh hơn.

## 5. Thế nào là "xong" (Definition of Done)

- [ ] Game chạy được, không lỗi mới.
- [ ] Đã tự chơi thử phần mình sửa.
- [ ] QA đã kiểm tra và ghi kết quả.
- [ ] Tài liệu liên quan đã cập nhật (README, GDD nếu đổi luật chơi).
- [ ] Trạng thái việc trên Notion đã chuyển sang Hoàn thành.

## 6. Quy tắc chung

- Không đưa mật khẩu, khóa API hay file cá nhân lên kho.
- File hình ảnh, âm thanh đặt đúng thư mục trong `assets/` và đặt tên theo [docs/ART.md](docs/ART.md).
- Gặp xung đột (conflict) mà không chắc cách sửa: hỏi trên Slack trước, không tự xoá code của người khác.
