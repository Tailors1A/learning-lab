import torch
import torch.nn as nn
import torchvision
import torchvision.transforms as T

device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
print("device:", device)

# 数据：只做 ToTensor，把像素从 0~255 缩放到 0~1
tf = T.ToTensor()
train_ds = torchvision.datasets.MNIST("./data", train=True,  download=True, transform=tf)
test_ds  = torchvision.datasets.MNIST("./data", train=False, download=True, transform=tf)
train_loader = torch.utils.data.DataLoader(train_ds, batch_size=64, shuffle=True)
test_loader  = torch.utils.data.DataLoader(test_ds,  batch_size=1000)

# 模型：和 Day2 的维度链完全一致 784 -> 128 -> 64 -> 10
model = nn.Sequential(
    nn.Flatten(),
    nn.Linear(784, 128), nn.ReLU(),
    nn.Linear(128, 64),  nn.ReLU(),
    nn.Linear(64, 10),
).to(device)

opt = torch.optim.Adam(model.parameters(), lr=1e-3)
loss_fn = nn.CrossEntropyLoss()

for epoch in range(5):
    model.train()
    for x, y in train_loader:
        x, y = x.to(device), y.to(device)
        opt.zero_grad()
        loss = loss_fn(model(x), y)
        loss.backward()
        opt.step()

    model.eval()
    correct = 0
    with torch.no_grad():
        for x, y in test_loader:
            x, y = x.to(device), y.to(device)
            correct += (model(x).argmax(1) == y).sum().item()
    print(f"epoch {epoch+1}: test acc = {correct/len(test_ds)*100:.2f}%")

torch.save(model.state_dict(), "mlp.pt")
print("saved mlp.pt")