import numpy as np
import paddle
import paddle.nn as nn

# 1. Force CPU execution and verify installation
paddle.set_device("cpu")
print("PaddlePaddle version:", paddle.__version__)
paddle.utils.run_check()

# 2. Define a simple model
class SimpleNet(nn.Layer):
    def __init__(self):
        super().__init__()
        self.fc = nn.Sequential(
            nn.Linear(4, 16),
            nn.ReLU(),
            nn.Linear(16, 2)
        )

    def forward(self, x):
        return self.fc(x)

model = SimpleNet()
loss_fn = nn.CrossEntropyLoss()
optimizer = paddle.optimizer.Adam(learning_rate=0.01, parameters=model.parameters())

# 3. Create synthetic training data (100 samples, 4 features, 2 classes)
x_train = paddle.randn([100, 4], dtype="float32")
y_train = paddle.randint(0, 2, shape=[100], dtype="int64")

# 4. Run Training Cycle
print("\n--- Starting Training ---")
model.train()
for epoch in range(5):
    logits = model(x_train)
    loss = loss_fn(logits, y_train)
    
    loss.backward()
    optimizer.step()
    optimizer.clear_grad()
    
    print(f"Epoch {epoch + 1} | Loss: {loss.item():.4f}")

# 5. Export Model for Inference
save_path = "./model"
input_spec = [paddle.static.InputSpec(shape=[None, 4], dtype="float32", name="x")]
paddle.jit.save(model, save_path, input_spec=input_spec)
print(f"\nModel exported to {save_path}")

# 6. Run Inference Cycle
print("\n--- Starting Inference ---")
# Option A: Dynamic graph evaluation
model.eval()
sample_input = paddle.randn([1, 4], dtype="float32")
with paddle.no_grad():
    dyn_out = model(sample_input)
print("Dynamic eval output:", dyn_out.numpy())

# Option B: Static inference model loading (production style)
loaded_model = paddle.jit.load(save_path)
static_out = loaded_model(sample_input)
print("Static JIT inference output:", static_out.numpy())

# Verify outputs match
np.testing.assert_allclose(dyn_out.numpy(), static_out.numpy(), rtol=1e-5)
print("\nSuccess: Training and inference cycles verified!")

