# Training a Simple Model on a Series of Numbers

## TL;DR

This project is a beginner-friendly example of machine learning written in C.

The model is trained on a simple dataset where each input `x` maps to an output `y`:

```text
y = x * 2
```

Instead of hardcoding the answer, the program starts with a random weight `w` and tries to learn the correct value using:

- a prediction formula: `y = x * w`
- a cost function to measure error
- mean squared error to calculate how wrong the model is
- gradient descent to slowly improve `w`

After training, the model should learn that:

```text
w ≈ 2
```

This small example introduces the basic ideas behind machine learning: prediction, error, loss, and optimization.

---

This project demonstrates how to train a very simple model using a small dataset of numbers.

The goal is to teach the model to learn the relationship between an input value `x` and an expected output value `y`.

## Training Data

The training data looks like this:

```c
{ 0, 0 }
{ 1, 2 }
{ 2, 4 }
{ 3, 6 }
{ 4, 8 }
```

Where:

```text
x -> input
y -> expected output
```

From the data, we can observe that:

```text
y = x * 2
```

However, the model does not know this yet. Instead, we assume the relationship is:

```text
y = x * w
```

Where `w` is a parameter, also called a weight.

The model needs to learn the correct value of `w`.

## Initializing the Weight

At the beginning, we do not know the correct value of `w`, so we start with a random number.

In C, `rand()` returns a random integer between `0` and `RAND_MAX`.

To convert that value into a floating-point number between `0` and `1`, we can use:

```c
(float) rand() / (float) RAND_MAX;
```

For example, if `RAND_MAX` is `5`, then:

```text
0 / 5 = 0
1 / 5 = 0.2
2 / 5 = 0.4
3 / 5 = 0.6
4 / 5 = 0.8
5 / 5 = 1
```

By default, random numbers may be the same every time the program runs unless we change the seed.

To make the random values different each time, we can use:

```c
srand(time(0));
```

Since `time(0)` changes over time, the seed changes as well.

For this example, we use a fixed seed so the results are reproducible:

```c
srand(69);
```

## Measuring Model Performance

To know whether the model is performing well, we need to compare its predictions with the expected outputs.

For each training example, the model calculates:

```c
float y = x * w;
```

Then it compares the predicted value with the expected value from the training data:

```c
float d = y - train[i][1];
```

Here, `d` represents the error.

To measure how bad the model is overall, we use the **mean squared error**.

The error is squared so that:

1. Negative errors become positive.
2. Larger errors are penalized more heavily.

```c
result += d * d;
```

After calculating the squared error for every training example, we divide by the number of examples to get the average error:

```c
result /= train_count;
```

## Cost Function

The full cost function looks like this:

```c
float cost(float w)
{
    float result = 0.0f;

    for (size_t i = 0; i < train_count; i++)
    {
        float x = train[i][0];        // Input value
        float y = x * w;              // Model prediction
        float d = y - train[i][1];    // Difference between prediction and expected output

        result += d * d;              // Squared error
    }

    result /= train_count;            // Average squared error

    return result;
}
```

This function tells us how badly the model is performing.

If the cost is large, the model is performing poorly.

If the cost is `0`, the model perfectly fits the training data.

This is called a **cost function** or **loss function**.

## Minimizing the Cost

Our goal is to find the value of `w` that makes the cost as small as possible.

Since `w` is the only parameter in this model, we can improve the model by slightly changing `w` and checking whether the cost gets better or worse.

For example:

```c
printf("%f\n", cost(w + eps));
```

Here, `eps` is a very small value used to slightly change `w`.

This allows us to estimate whether increasing `w` makes the cost go up or down.

## Using the Derivative

We can think of the cost function as a mathematical function.

If the cost function forms a curve, the derivative tells us the direction in which the function is increasing.

To reduce the cost, we move in the opposite direction.

The derivative can be approximated using:

```text
f(a + h) - f(a)
---------------
       h
```

In code, this becomes:

```c
float dcost = (cost(w + eps) - cost(w)) / eps;
```

Then we update `w` by moving in the opposite direction of the derivative:

```c
w -= dcost;
```

However, this step may be too large and cause the model to overshoot the minimum.

To prevent that, we multiply the derivative by a small learning rate:

```c
float rate = 1e-3;
w -= rate * dcost;
```

## Training Loop

The full training loop looks like this:

```c
for (size_t i = 0; i < 500; i++)
{
    float dcost = (cost(w + eps) - cost(w)) / eps;

    w -= rate * dcost;

    printf("cost = %f, w = %f\n", cost(w), w);
}
```

In each iteration:

1. The program estimates the direction in which the cost increases.
2. It moves `w` slightly in the opposite direction.
3. The cost becomes smaller over time.
4. The value of `w` gets closer to the correct value.

Since the training data follows this pattern:

```text
y = x * 2
```

The model should eventually learn that:

```text
w ≈ 2
```

## Summary

This example demonstrates the basic idea behind machine learning:

1. Start with a random parameter.
2. Use the model to make predictions.
3. Measure how wrong the predictions are using a cost function.
4. Adjust the parameter to reduce the cost.
5. Repeat until the model performs well.

Although this example is very simple, it introduces the core concepts behind training machine learning models.
