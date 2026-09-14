import struct
import torch
import torch.nn as nn

model = nn.Sequential(
    nn.Flatten(),
    nn.Linear(784, 128), nn.ReLU(),
    nn.Linear(128, 64),  nn.ReLU(),
    nn.Linear(64, 10),
)
model.load_state_dict(torch.load("mlp.pt"))
model.eval()

linears = [m for m in model if isinstance(m, nn.Linear)]   # 取出3个全连接层

with open("mlp_weights.bin", "wb") as f:
    f.write(struct.pack("<I", len(linears)))        # 头部：层数
    for lin in linears:
        W = lin.weight.detach().cpu().numpy()       # 形状 (out, in)
        b = lin.bias.detach().cpu().numpy()         # 形状 (out,)
        out_dim, in_dim = W.shape
        f.write(struct.pack("<II", in_dim, out_dim))   # 每层头部：输入维、输出维
        f.write(W.astype("<f4").tobytes())             # 权重
        f.write(b.astype("<f4").tobytes())             # 偏置

print("done, wrote mlp_weights.bin")