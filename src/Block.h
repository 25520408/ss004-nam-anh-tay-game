#pragma once

// Mot khoi Tetris nam trong o 4x4. Moi loai khoi la mot lop con,
// va cach xoay duoc chon luc chay (da hinh) qua ham ao rotate().
enum BlockType { BLOCK_I, BLOCK_O, BLOCK_T, BLOCK_S, BLOCK_Z, BLOCK_J, BLOCK_L, BLOCK_COUNT };

class Block {
public:
    static const int SIZE = 4;

    virtual ~Block() {}

    char cell(int row, int col) const { return shape[row][col]; }
    bool filled(int row, int col) const { return shape[row][col] != ' '; }
    char symbol() const { return sym; }

    virtual void rotate();       // xoay 90 do theo chieu kim dong ho
    virtual void rotateBack();   // xoay nguoc lai khi vi tri moi bi chan
    virtual Block* clone() const = 0;

protected:
    Block(char symbol, const char* r0, const char* r1, const char* r2, const char* r3);
    void rotateSquare(int n, bool clockwise);   // xoay phan n x n o goc tren trai

    char shape[SIZE][SIZE];
    char sym;
};

// Khoi I dai 4 o nen xoay trong ca o 4x4.
class IBlock : public Block {
public:
    IBlock();
    void rotate() override;
    void rotateBack() override;
    Block* clone() const override { return new IBlock(*this); }
};

// Khoi O xoay thi van nhu cu.
class OBlock : public Block {
public:
    OBlock();
    void rotate() override {}
    void rotateBack() override {}
    Block* clone() const override { return new OBlock(*this); }
};

// Cac khoi con lai dung cach xoay mac dinh trong o 3x3.
class TBlock : public Block { public: TBlock(); Block* clone() const override { return new TBlock(*this); } };
class SBlock : public Block { public: SBlock(); Block* clone() const override { return new SBlock(*this); } };
class ZBlock : public Block { public: ZBlock(); Block* clone() const override { return new ZBlock(*this); } };
class JBlock : public Block { public: JBlock(); Block* clone() const override { return new JBlock(*this); } };
class LBlock : public Block { public: LBlock(); Block* clone() const override { return new LBlock(*this); } };

Block* createBlock(int type);
