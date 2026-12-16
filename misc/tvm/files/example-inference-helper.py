import tvm
from tvm import relax
from tvm.relax.frontend import nn

class MLP(nn.Module):
    def __init__(self):
        super().__init__()
        self.fc1 = nn.Linear(784, 256)
        self.relu = nn.ReLU()
        self.fc2 = nn.Linear(256, 10)

    def forward(self, x: nn.Tensor):
        return self.fc2(self.relu(self.fc1(x)))

mod, _ = MLP().export_tvm(spec={"forward": {"x": nn.spec.Tensor(("n", 784), "float32")}})
target = tvm.target.Target("llvm")
with target:
    mod = relax.get_pipeline("default")(mod)
ex = tvm.compile(mod, target=target)
ex.export_library("mlp_deploy.so")

print("Exported mlp_deploy.so successfully")
