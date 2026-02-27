# Contributing to Warehouse IoT Security System

Thank you for your interest in contributing to this project! This document provides guidelines and information for contributors.

## 🤝 How to Contribute

### Reporting Bugs

1. **Search existing issues** before creating a new one
2. Use the bug report template and provide:
   - Clear description of the issue
   - Steps to reproduce
   - Expected vs actual behavior
   - Hardware setup details
   - Error messages or logs
   - Environment details (OS, Arduino IDE version, etc.)

### Suggesting Features

1. **Check existing feature requests** first
2. Provide a clear description of the feature
3. Explain the use case and benefits
4. Consider implementation complexity
5. Discuss breaking changes if any

### Code Contributions

#### Before You Start

1. **Fork the repository** to your GitHub account
2. **Create a new branch** for your feature/fix
3. **Follow the coding standards** outlined below
4. **Test thoroughly** before submitting

#### Coding Standards

- **Code Style**: Follow Arduino conventions
- **Comments**: Add meaningful comments for complex logic
- **Variable Names**: Use descriptive names (camelCase)
- **Constants**: Use UPPER_CASE for constants
- **Functions**: Keep functions small and focused
- **Documentation**: Update README and other docs as needed

#### Example Code Style:

```cpp
// Good example
#define TEMP_LIMIT 30.0f
#define HUMIDITY_LIMIT 95.0f

void checkEnvironmentalConditions(float temperature, float humidity) {
  // Check if temperature exceeds limit
  if (temperature > TEMP_LIMIT) {
    Serial.println("Temperature alert: " + String(temperature));
    triggerAlert();
  }
  
  // Check humidity levels
  if (humidity > HUMIDITY_LIMIT) {
    Serial.println("Humidity alert: " + String(humidity));
    triggerAlert();
  }
}
```

## 📋 Development Workflow

### 1. Setup Development Environment

```bash
# Clone your fork
git clone https://github.com/YOUR_USERNAME/Warehouse_IoT_Project.git
cd Warehouse_IoT_Project

# Add original repository as upstream
git remote add upstream https://github.com/nandunanofficial/Warehouse_IoT_Project.git
```

### 2. Create Feature Branch

```bash
# Create and switch to new branch
git checkout -b feature/your-feature-name

# Or for bug fixes
git checkout -b fix/your-bug-fix-name
```

### 3. Make Changes

- Write clean, documented code
- Add tests if applicable
- Update documentation
- Test on actual hardware when possible

### 4. Commit Changes

```bash
# Stage your changes
git add .

# Commit with descriptive message
git commit -m "feat: add temperature calibration feature

- Add calibration mode for DHT sensors
- Update README with calibration instructions
- Add calibration function to main sketch"
```

### 5. Push and Create Pull Request

```bash
# Push to your fork
git push origin feature/your-feature-name

# Create Pull Request on GitHub
```

## 📝 Pull Request Guidelines

### PR Requirements

- **Clear title** describing the change
- **Detailed description** of what was changed and why
- **Related issues** referenced (fixes #123)
- **Tests passed** on your setup
- **Documentation updated** if needed
- **No merge conflicts**

### PR Template

```markdown
## Description
Brief description of changes made.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Testing
- [ ] Tested on actual hardware
- [ ] Simulation tested
- [ ] Code compiles without errors

## Checklist
- [ ] Code follows project style guidelines
- [ ] Self-review completed
- [ ] Documentation updated
- [ ] No breaking changes (or clearly documented)
```

## 🏷️ Label System

- `bug`: Bug reports and fixes
- `enhancement`: New features and improvements
- `documentation`: Documentation changes
- `hardware`: Hardware-related issues
- `good first issue`: Good for new contributors
- `help wanted`: Community help needed
- `priority: high`: High priority issues
- `priority: low`: Low priority issues

## 🐛 Bug Report Template

```markdown
**Bug Description**
Clear and concise description of the bug.

**To Reproduce**
Steps to reproduce the behavior:
1. Power on the system
2. Scan RFID card
3. Observe error

**Expected Behavior**
What you expected to happen.

**Actual Behavior**
What actually happened.

**Hardware Setup**
- ESP32 Board: [Model]
- Sensors: [List]
- Power Supply: [Details]
- Connections: [Brief description]

**Environment**
- OS: [e.g. Windows 10, macOS 12.0]
- Arduino IDE Version: [e.g. 1.8.19]
- Library Versions: [List]

**Additional Context**
Any other relevant information, logs, or screenshots.
```

## 💡 Feature Request Template

```markdown
**Feature Description**
Clear description of the proposed feature.

**Problem Statement**
What problem does this feature solve?

**Proposed Solution**
How should this feature work?

**Alternatives Considered**
Other approaches you've considered.

**Additional Context**
Any other relevant information or use cases.
```

## 🧪 Testing Guidelines

### Hardware Testing

- Test on actual ESP32 hardware
- Verify all sensor connections
- Test RFID functionality
- Check Firebase connectivity
- Validate servo operations

### Software Testing

- Code compiles without warnings/errors
- Serial output is informative
- Error handling works correctly
- Memory usage is reasonable
- Performance is acceptable

### Test Scenarios

1. **Normal Operation**: All sensors working, WiFi connected
2. **No WiFi**: System behavior without internet
3. **Sensor Failure**: Behavior when sensors disconnect
4. **Invalid RFID**: Response to unauthorized cards
5. **Environmental Alerts**: Alert system functionality

## 📚 Documentation Standards

### README Updates

- Keep README current with features
- Update installation instructions
- Add new configuration options
- Include troubleshooting tips

### Code Comments

- Comment complex algorithms
- Explain hardware-specific code
- Document configuration options
- Add usage examples

## 🏆 Recognition

Contributors will be recognized in:
- README contributors section
- Release notes
- Project documentation

## 📞 Getting Help

- Create an issue for questions
- Check existing discussions
- Review documentation
- Join community discussions

## 📄 License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing to the Warehouse IoT Security System! 🎉
