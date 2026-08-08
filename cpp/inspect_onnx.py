import onnx

model = onnx.load("best.onnx")

print("=" * 50)
print("Inputs")
print("=" * 50)

for inp in model.graph.input:
    shape = []
    for d in inp.type.tensor_type.shape.dim:
        shape.append(d.dim_value if d.dim_value else d.dim_param)
    print(inp.name, shape)

print("\n" + "=" * 50)
print("Outputs")
print("=" * 50)

for out in model.graph.output:
    shape = []
    for d in out.type.tensor_type.shape.dim:
        shape.append(d.dim_value if d.dim_value else d.dim_param)
    print(out.name, shape)