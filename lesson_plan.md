Below is a structured roadmap you can turn into a multi-week lesson plan. I’ll focus on:

- First-principles math and algorithms
- How you might structure C++ implementations
- Pseudocode sketches (schematic, not copy‑pastable C++)

You can choose the pacing (e.g., 2–3 lessons per week).

---

## Overview Roadmap

1. **Foundations**
   - Linear algebra, calculus, probability (only the parts you need)
   - C++ numerics and data structures

2. **Basic Neural Networks**
   - Perceptron and multilayer perceptron (MLP)
   - Backpropagation, loss functions, training loops

3. **Sequence Models**
   - Embeddings, RNNs, LSTMs/GRUs
   - Sequence training and evaluation

4. **Transformers**
   - Attention from scratch
   - Multi-head attention, positional encodings, Transformer block

5. **LLMs**
   - Tokenization (BPE), causal transformers
   - Sampling (top‑k, nucleus, temperature)
   - Practical considerations: scaling, optimization, and evaluation

---

## Phase 0 – Mathematical & C++ Foundations (2–3 lessons)

### Lesson 0.1 – Linear Algebra Essentials for NNs

**Goal:** Be very comfortable with the operations neural nets use.

**Theory**

- Vectors, matrices, and tensors
- Matrix multiplication as composition of linear maps
- Dot product and norms
- Broadcasting concepts (even if you don’t implement fully at first)

Mathematically:

- Forward pass for one layer:
  \[
  \mathbf{z} = W \mathbf{x} + \mathbf{b}
  \]
  where \(W \in \mathbb{R}^{d_{\text{out}} \times d_{\text{in}}}\), \(\mathbf{x} \in \mathbb{R}^{d_{\text{in}}}\), \(\mathbf{b} \in \mathbb{R}^{d_{\text{out}}}\).

**Implementation tasks**

- Write a simple **Matrix** and **Vector** type.
- Implement:
  - Matrix–vector multiply
  - Matrix–matrix multiply
  - Elementwise operations

**Pseudocode sketch**

```cpp
struct Vector {
    int size;
    double* data;
};

struct Matrix {
    int rows;
    int cols;
    double* data;
};

Vector matvec(const Matrix& W, const Vector& x) {
    Vector z;
    // allocate z with size = W.rows
    for (int i = 0; i < W.rows; ++i) {
        double sum = 0.0;
        for (int j = 0; j < W.cols; ++j) {
            sum += W(i, j) * x(j); // define operator() for Matrix
        }
        z(i) = sum;
    }
    return z;
}
```

You’ll fill in constructors, memory management, etc., yourself.

---

### Lesson 0.2 – Calculus & Gradients

**Goal:** Understand what backprop is computing.

**Theory**

- Derivatives of simple functions: \(f(x) = x^2\), \(f(x) = \sin x\), etc.
- Partial derivatives and gradient vectors:
  \[
  \nabla f(\mathbf{x}) = \left( \frac{\partial f}{\partial x_1}, \dots, \frac{\partial f}{\partial x_n} \right)
  \]
- Chain rule in multivariate form:
  \[
  \frac{dL}{dx} = \frac{dL}{dz} \cdot \frac{dz}{dx}
  \]

**Implementation tasks**

- Write functions that **compute gradients by hand** for small expressions (no autodiff yet).
- Example: given \(f(x, y) = x^2 y + \sin y\), code explicit formulas.

**Pseudocode sketch**

```cpp
struct Grad2 {
    double df_dx;
    double df_dy;
};

Grad2 grad_f(double x, double y) {
    Grad2 g;
    g.df_dx = 2.0 * x * y;
    g.df_dy = x * x + std::cos(y);
    return g;
}
```

---

### Lesson 0.3 – C++ Numerics & Project Structure

**Goal:** Set up a playground for all later lessons.

**Tasks**

- Decide on:
  - Header organization (e.g., `tensor.hpp`, `nn_layers.hpp`, `optimizers.hpp`)
  - Namespaces (e.g., `nn::`, `math::`)
  - Build system (CMake or simple makefile)
- Implement a compact error-handling mechanism for numerical ops.
- Implement random number generation and initialization utilities.

**Pseudocode sketch**

```cpp
namespace math {
    double uniform(double min, double max);
    double normal(double mean, double stddev);
}

namespace nn {
    Matrix random_matrix(int rows, int cols);
    Vector random_vector(int size);
}
```

---

## Phase 1 – Feedforward Neural Networks (3–4 lessons)

### Lesson 1.1 – Single Neuron & Activation Functions

**Goal:** Understand the simplest building block.

**Theory**

- A neuron:
  \[
  y = \sigma(\mathbf{w}^\top \mathbf{x} + b)
  \]
- Common activations:
  - Sigmoid \(\sigma(x) = \frac{1}{1 + e^{-x}}\)
  - Tanh
  - ReLU \(\text{ReLU}(x) = \max(0, x)\)

**Implementation tasks**

- Implement these activations and their derivatives.

**Pseudocode sketch**

```cpp
double relu(double x) {
    return x > 0.0 ? x : 0.0;
}

double relu_grad(double x) {
    return x > 0.0 ? 1.0 : 0.0;
}
```

---

### Lesson 1.2 – Dense Layer Forward Pass

**Goal:** Implement forward propagation for a fully connected layer.

**Theory**

- Dense layer:
  \[
  \mathbf{y} = \sigma(W \mathbf{x} + \mathbf{b})
  \]

**Implementation tasks**

- Create a `DenseLayer` type with parameters \(W\), \(\mathbf{b}\).
- Implement a `forward` method.

**Pseudocode sketch**

```cpp
struct DenseLayer {
    Matrix W;
    Vector b;

    Vector forward(const Vector& x) const {
        Vector z = matvec(W, x);
        for (int i = 0; i < z.size; ++i) {
            z(i) += b(i);
            z(i) = relu(z(i)); // or configurable activation
        }
        return z;
    }
};
```

---

### Lesson 1.3 – Loss Functions & Gradient Descent

**Goal:** Learn how to measure error and update weights.

**Theory**

- Mean squared error (MSE):
  \[
  L = \frac{1}{N} \sum_{i=1}^N \|\hat{\mathbf{y}}^{(i)} - \mathbf{y}^{(i)}\|^2
  \]
- Cross entropy for classification:
  \[
  L = -\sum_{k} y_k \log \hat{y}_k
  \]
- Gradient descent update:
  \[
  \theta \leftarrow \theta - \eta \frac{\partial L}{\partial \theta}
  \]

**Implementation tasks**

- Implement MSE and softmax + cross entropy.
- Implement a simple SGD optimizer.

**Pseudocode sketch**

```cpp
double mse_loss(const Vector& y_pred, const Vector& y_true) {
    double sum = 0.0;
    for (int i = 0; i < y_pred.size; ++i) {
        double diff = y_pred(i) - y_true(i);
        sum += diff * diff;
    }
    return sum / y_pred.size;
}

void sgd_update(Matrix& W, Matrix& dW, double lr) {
    for (int i = 0; i < W.rows; ++i)
        for (int j = 0; j < W.cols; ++j)
            W(i, j) -= lr * dW(i, j);
}
```

---

### Lesson 1.4 – Backpropagation for an MLP

**Goal:** Implement your own backprop for a small network.

**Theory**

- For layer \(l\):
  - Forward: \(\mathbf{z}^{(l)} = W^{(l)} \mathbf{a}^{(l-1)} + \mathbf{b}^{(l)}\)
  - Activation: \(\mathbf{a}^{(l)} = \sigma^{(l)}(\mathbf{z}^{(l)})\)
- Backward:
  \[
  \delta^{(l)} = \left( W^{(l+1)} \right)^\top \delta^{(l+1)} \odot \sigma^{(l)'}(\mathbf{z}^{(l)})
  \]
  \[
  \frac{\partial L}{\partial W^{(l)}} = \delta^{(l)} {\mathbf{a}^{(l-1)}}^\top
  \]
  \[
  \frac{\partial L}{\partial \mathbf{b}^{(l)}} = \delta^{(l)}
  \]

**Implementation tasks**

- For a 2-layer MLP:
  - Store intermediate activations \(\mathbf{z}^{(l)}, \mathbf{a}^{(l)}\).
  - Implement backward pass step-by-step.
- Test gradients against finite differences for sanity.

**Pseudocode sketch (conceptual)**

```cpp
struct MLP {
    DenseLayer layer1;
    DenseLayer layer2;

    struct Cache {
        Vector x;
        Vector z1, a1;
        Vector z2, a2;
    };

    Cache forward_with_cache(const Vector& x) const {
        Cache cache;
        cache.x = x;
        cache.z1 = matvec(layer1.W, x) + layer1.b;
        cache.a1 = apply_activation(cache.z1);

        cache.z2 = matvec(layer2.W, cache.a1) + layer2.b;
        cache.a2 = softmax(cache.z2);
        return cache;
    }

    void backward(const Cache& c, const Vector& y_true,
                  Matrix& dW1, Vector& db1,
                  Matrix& dW2, Vector& db2) const {

        // compute delta2 from loss derivative wrt z2
        Vector delta2 = grad_cross_entropy_softmax(c.a2, y_true); // size = output_dim

        // gradients for second layer
        dW2 = outer(delta2, c.a1);
        db2 = delta2;

        // backprop to first layer
        Vector delta1 = matvec(transpose(layer2.W), delta2);
        for (int i = 0; i < delta1.size; ++i)
            delta1(i) *= relu_grad(c.z1(i));

        dW1 = outer(delta1, c.x);
        db1 = delta1;
    }
};
```

---

### Lesson 1.5 – Training Loop & Dataset API

**Goal:** Run end-to-end training on a small toy dataset.

**Tasks**

- Define a simple dataset interface (e.g., in-memory vectors).
- Implement:
  - Epoch loop
  - Mini-batching
  - Logging loss

**Pseudocode sketch**

```cpp
struct Sample {
    Vector x;
    Vector y;
};

struct Dataset {
    std::vector<Sample> samples;
    // functions to shuffle, iterate in batches
};

void train(MLP& model, Dataset& data, int epochs, double lr) {
    for (int e = 0; e < epochs; ++e) {
        shuffle(data.samples);
        for (Batch batch : make_batches(data.samples, batch_size)) {
            // forward, backward, accumulate gradients
            // apply SGD updates
        }
        // compute and print epoch loss
    }
}
```

---

## Phase 2 – Sequence Models & RNNs (2–3 lessons)

### Lesson 2.1 – Embeddings & Sequence Representation

**Goal:** Represent text or sequences numerically.

**Theory**

- Vocabulary mapping: tokens \(\rightarrow\) integer IDs.
- Embedding matrix \(E \in \mathbb{R}^{V \times d}\) converting ID to vector:
  \[
  \mathbf{e}_t = E_{i_t}
  \]

**Implementation tasks**

- Write a `Vocab` that maps string → id and id → string.
- Implement an `Embedding` layer:
  - Given a sequence of IDs, returns a sequence of vectors.

**Pseudocode sketch**

```cpp
struct Vocab {
    std::unordered_map<std::string, int> token_to_id;
    std::vector<std::string> id_to_token;
};

struct Embedding {
    Matrix E; // rows = vocab size, cols = embed dim

    Vector lookup(int token_id) const {
        // return row token_id of E
    }

    std::vector<Vector> forward(const std::vector<int>& token_ids) const {
        std::vector<Vector> seq;
        for (int id : token_ids) {
            seq.push_back(lookup(id));
        }
        return seq;
    }
};
```

---

### Lesson 2.2 – Simple RNN Forward & Backward

**Goal:** Implement a vanilla RNN cell.

**Theory**

- RNN recurrence:
  \[
  \mathbf{h}_t = \tanh(W_{xh} \mathbf{x}_t + W_{hh} \mathbf{h}_{t-1} + \mathbf{b}_h)
  \]
  \[
  \mathbf{y}_t = W_{hy} \mathbf{h}_t + \mathbf{b}_y
  \]

- Backprop through time (BPTT): gradients flow along the time dimension.

**Implementation tasks**

- Implement an `RNNCell` with forward and backward for a whole sequence.
- Store all \(h_t\) in a cache for the backward pass.

**Pseudocode sketch (core idea)**

```cpp
struct RNNCell {
    Matrix W_xh, W_hh, W_hy;
    Vector b_h, b_y;

    struct RNNCache {
        std::vector<Vector> x_t;
        std::vector<Vector> h_t;
        std::vector<Vector> y_t;
    };

    RNNCache forward_sequence(const std::vector<Vector>& x_seq) const {
        RNNCache cache;
        cache.x_t = x_seq;
        cache.h_t.resize(x_seq.size());
        cache.y_t.resize(x_seq.size());

        Vector h_prev = zero_vector(hidden_dim);
        for (size_t t = 0; t < x_seq.size(); ++t) {
            Vector h = tanh(W_xh * x_seq[t] + W_hh * h_prev + b_h);
            Vector y = W_hy * h + b_y;
            cache.h_t[t] = h;
            cache.y_t[t] = y;
            h_prev = h;
        }
        return cache;
    }

    // backward_sequence(...) computes gradients by iterating t from T-1 down to 0
};
```

---

### Lesson 2.3 – Character-level RNN Language Model

**Goal:** Build a small LM that predicts next character.

**Tasks**

- Dataset: a text file → sequences of character IDs.
- Model: embedding + RNN + linear output + softmax.
- Train to predict next char at each time step.

You’ll reuse your training loop, but with sequence loss (sum of token losses).

---

## Phase 3 – Attention & Transformers (3–4 lessons)

### Lesson 3.1 – Scaled Dot-Product Attention

**Goal:** Implement the core attention operation.

**Theory**

Given queries \(Q\), keys \(K\), values \(V\):

\[
\text{Attention}(Q, K, V) = \text{softmax}\left(\frac{Q K^\top}{\sqrt{d_k}}\right)V
\]

- Understand the shapes:
  - \(Q \in \mathbb{R}^{T_q \times d_k}\)
  - \(K \in \mathbb{R}^{T_k \times d_k}\)
  - \(V \in \mathbb{R}^{T_k \times d_v}\)

**Implementation tasks**

- Implement:
  - Function to compute attention scores \(S = \frac{Q K^\top}{\sqrt{d_k}}\)
  - Apply masking (e.g., causal mask for language modeling)
  - softmax over rows
  - Multiply by \(V\)

**Pseudocode sketch**

```cpp
Matrix scaled_dot_product_attention(const Matrix& Q,
                                    const Matrix& K,
                                    const Matrix& V,
                                    const Mask& mask) {
    Matrix scores = (Q * transpose(K)) / std::sqrt(d_k);

    apply_mask(scores, mask); // set masked positions to very negative

    Matrix weights = row_softmax(scores);
    Matrix output = weights * V;
    return output;
}
```

---

### Lesson 3.2 – Multi-Head Attention & Residuals

**Goal:** Build a full attention layer.

**Theory**

- Linear projections:
  \[
  Q = X W_Q, \quad K = X W_K, \quad V = X W_V
  \]
- Multi-head attention: split \(d_{\text{model}}\) into multiple heads, compute attention per head, then concatenate and apply \(W_O\).
- Residual connections:
  \[
  \text{output} = X + \text{Dropout}(\text{MHA}(X))
  \]

**Implementation tasks**

- Implement:
  - `MultiHeadAttention` class with:
    - projection matrices \( W_Q, W_K, W_V, W_O \)
  - Residual + layer norm (see next lesson).

**Pseudocode sketch**

```cpp
struct MultiHeadAttention {
    int num_heads;
    int d_model;
    int d_k;

    std::vector<Matrix> W_Q, W_K, W_V; // one per head
    Matrix W_O;

    Matrix forward(const Matrix& X, const Mask& mask) const {
        // For each head:
        //   compute Q_h, K_h, V_h
        //   compute attention_h = scaled_dot_product_attention(...)
        // Concatenate attention_h along feature dimension
        // Apply W_O to concatenated result
    }
};
```

---

### Lesson 3.3 – Layer Norm & Feedforward Network

**Goal:** Complete the Transformer block.

**Theory**

- Layer normalization:
  \[
  \text{LayerNorm}(\mathbf{x}) = \frac{\mathbf{x} - \mu}{\sqrt{\sigma^2 + \epsilon}} \odot \gamma + \beta
  \]
- Position-wise feedforward:
  \[
  \text{FFN}(\mathbf{x}) = \text{ReLU}(\mathbf{x} W_1 + \mathbf{b}_1) W_2 + \mathbf{b}_2
  \]

**Implementation tasks**

- Implement layer norm for each position.
- Implement FFN layer with residual connection.

**Pseudocode sketch**

```cpp
struct LayerNorm {
    Vector gamma;
    Vector beta;
    double eps;

    Vector forward(const Vector& x) const {
        double mean = compute_mean(x);
        double var  = compute_var(x, mean);
        Vector x_hat = (x - mean) / std::sqrt(var + eps);
        // elementwise: gamma * x_hat + beta
    }
};

struct TransformerBlock {
    MultiHeadAttention mha;
    LayerNorm ln1;
    LayerNorm ln2;
    FeedForward ffn;

    Matrix forward(const Matrix& X, const Mask& mask) const {
        Matrix attn_out = mha.forward(X, mask);
        Matrix X1 = X + attn_out;     // residual
        Matrix X1_norm = apply_layer_norm(X1, ln1);

        Matrix ffn_out = ffn.forward(X1_norm);
        Matrix X2 = X1_norm + ffn_out; // residual
        Matrix X2_norm = apply_layer_norm(X2, ln2);
        return X2_norm;
    }
};
```

---

### Lesson 3.4 – Positional Encodings

**Goal:** Give the model a notion of order.

**Theory**

Standard sinusoidal positional encodings:

\[
\text{PE}_{(pos, 2i)} = \sin\left(\frac{pos}{10000^{2i / d_{\text{model}}}}\right)
\]
\[
\text{PE}_{(pos, 2i+1)} = \cos\left(\frac{pos}{10000^{2i / d_{\text{model}}}}\right)
\]

**Implementation tasks**

- Implement function to generate positional encodings up to a max length.
- Add them to input embeddings.

**Pseudocode sketch**

```cpp
Matrix positional_encoding(int max_len, int d_model) {
    Matrix PE(max_len, d_model);
    for (int pos = 0; pos < max_len; ++pos) {
        for (int i = 0; i < d_model; ++i) {
            double angle = pos / std::pow(10000.0, (2.0 * (i / 2)) / d_model);
            if (i % 2 == 0)
                PE(pos, i) = std::sin(angle);
            else
                PE(pos, i) = std::cos(angle);
        }
    }
    return PE;
}
```

---

## Phase 4 – Building a Tiny Transformer Language Model (2–3 lessons)

### Lesson 4.1 – Causal Transformer LM Architecture

**Goal:** Put all previous components together.

**Model structure**

- Input: sequence of token IDs.
- Steps:
  1. Embedding + positional encodings.
  2. Stack of \(N\) Transformer blocks with **causal mask** (no peeking ahead).
  3. Linear projection to logits over vocabulary.
  4. Softmax for probabilities.

**Implementation tasks**

- Implement a `CausalMask` where positions can only attend to indices \(\leq t\).
- Implement a `TransformerLM` class with:
  - Embedding layer
  - Positional encodings
  - Vector of `TransformerBlock`s
  - Output projection

**Pseudocode sketch**

```cpp
struct TransformerLM {
    Vocab vocab;
    Embedding embed;
    std::vector<TransformerBlock> blocks;
    Matrix W_out; // d_model x vocab_size

    Matrix forward(const std::vector<int>& token_ids) const {
        Matrix X = embed.forward_matrix(token_ids); // shape: T x d_model
        Matrix PE = positional_encoding(T, d_model);
        X = X + PE_slice(PE, T);

        Mask causal_mask = make_causal_mask(T);
        for (const auto& block : blocks) {
            X = block.forward(X, causal_mask);
        }

        Matrix logits = X * W_out; // shape: T x vocab_size
        return logits;
    }
};
```

---

### Lesson 4.2 – Tokenization & BPE

**Goal:** Understand how LLMs turn text into tokens.

**Theory**

- Basic tokenization (whitespace, punctuation).
- Subword tokenization (Byte Pair Encoding):
  - Start with characters.
  - Iteratively merge most frequent adjacent pairs into new tokens.
- For learning, you can implement a simplified BPE.

**Implementation tasks**

- Implement:
  - A simple tokenizer that splits text into tokens.
  - A small BPE trainer on your corpus.
  - An encoder that maps text → token IDs using learned merges.

---

### Lesson 4.3 – Sampling Strategies

**Goal:** Turn model logits into generated text.

**Theory**

Given logits \(\mathbf{z}\):

- Softmax with temperature \(T\):
  \[
  p_i = \frac{\exp(z_i / T)}{\sum_j \exp(z_j / T)}
  \]
- Greedy sampling: pick argmax.
- Top‑\(k\): restrict to top \(k\) probabilities.
- Nucleus (top‑\(p\)): restrict to smallest set of tokens whose cumulative probability ≥ \(p\).

**Implementation tasks**

- Implement:
  - Temperature scaling.
  - Functions for top‑\(k\) and top‑\(p\) filtering.
  - Random sampling from a categorical distribution.

**Pseudocode sketch**

```cpp
int sample_token(const Vector& logits, double temperature,
                 int top_k, double top_p) {
    Vector scaled = logits / temperature;
    Vector probs = softmax(scaled);

    Vector filtered = apply_top_k_top_p(probs, top_k, top_p);
    normalize(filtered);

    // sample based on filtered probabilities
    int token_id = sample_categorical(filtered);
    return token_id;
}
```

---

## Phase 5 – Scaling, Training, and Evaluation (optional deep dive)

If you want to go further:

- Optimizers: Adam, AdamW
- Regularization: dropout, weight decay
- Data pipeline: sharding, batching large datasets
- Evaluation metrics: perplexity for LMs
- Mixed precision and GPU acceleration (eventually HIP/ROCm, but you can start CPU‑only)

---

## Suggested Milestone Projects

1. **Milestone 1:** From-scratch MLP classifier on a simple dataset (e.g., 2D points or small tabular data).
2. **Milestone 2:** Character-level RNN that generates text resembling a chosen corpus.
3. **Milestone 3:** Tiny Transformer LM (e.g., few layers, small \(d_{\text{model}}\)) that can generate short sentences from a toy corpus.
4. **Milestone 4 (advanced):** Implement simplified BPE and use it for your Transformer LM’s tokenization.

---

## How to Use This as a Lesson Plan

You could structure this as:

- **Week 1:** Phase 0 (math + basic numerics)
- **Week 2:** Phase 1 (MLP + backprop)
- **Week 3:** Phase 2 (RNN + char LM)
- **Weeks 4–5:** Phase 3–4 (Transformer + tiny LM)
- **Week 6+:** Scaling, optimizers, and experiments

For each lesson:
- Start with the theory section.
- Derive formulas yourself.
- Implement the pseudocode structures in actual C++ with your own design decisions.
- Run small experiments and visualize results.

---

If you’d like, follow‑ups you could ask:

- “Help me design the C++ class layout for the whole tiny Transformer LM.”
- “Walk me through deriving backprop for my 2-layer MLP step by step.”
- “Show me pseudocode for Adam optimizer and how to integrate it with my existing SGD training loop.”
- “Help me design a small BPE tokenizer implementation in C++ from scratch.”