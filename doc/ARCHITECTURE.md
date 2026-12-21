# Architecture

This document outlines several architecture choices.

## Overview

```mermaid
flowchart TD
    Runtime --> Project & Scene
    Project & Scene --> Scripting
    Scripting --> Physics & Audio & Networking
    Physics & Audio & Networking --> Asset
    Asset --> Renderer
    Renderer --> Graphics
    Graphics --> Math
    Math --> Core
```

Arrows show the intended top-to-bottom layering, rather than a complete list of module dependencies.
