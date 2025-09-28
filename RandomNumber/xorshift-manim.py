from manim import *

class RandomNumberComparison(Scene):
    def authors(self):
        # --- 1. Authors ---
        title = Title("Random Algorithms Comparison").arrange(DOWN, buff=0.4)
        subtitle = Text("Xorshift, Middle Square Method and LFSR", font_size=28).next_to(title, DOWN, buff=0.2)
        self.play(Write(title), FadeIn(subtitle, shift=UP))
        self.wait(2)
        self.play(FadeOut(title))

        authors = VGroup(
            Text("Authors:", font_size=36, color=BLUE),
            Text("1. Stefan Hromada", font_size=32),
            Text("2. Felix Flasch", font_size=32),
            Text("3. Cahya Wirawan", font_size=32)
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.4).to_edge(LEFT, buff=2.75).to_edge(UP, buff=3)

        self.play(LaggedStart(FadeOut(subtitle), Write(authors), lag_ratio=0.5))
        self.wait(3)
        self.play(FadeOut(authors))

    def xorshift_intro(self):
        # --- Title ---
        title = Text("Xorshift Algorithm", font_size=48).to_edge(UP, buff=3)
        subtitle = Text("Pseudo-Random Number Generation", font_size=32).next_to(title, DOWN, buff=0.3)
        self.play(Write(title), Write(subtitle), run_time=1)
        self.wait(1)
        self.play(FadeOut(title), FadeOut(subtitle))
        self.wait(0.5)
        
        xorshift = VGroup(
            Text("Xorshift Algorithm", font_size=32, weight=BOLD),
            Text("The Xorshift algorithm is a fast and simple", font_size=28),
            Text("pseudo-random number generator developed by George Marsaglia.", font_size=28),
            Text("It has two main operations: XOR (exclusive OR) and bit shift,", font_size=28),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.2).to_edge(LEFT, buff=1.0).to_edge(UP, buff=1)
        
        xorshift_advantages = VGroup(
            Text("Advantages:", font_size=28, weight=BOLD),
            Text("  - Very fast", font_size=28),
            Text("  - Simple to implement", font_size=28),
            Text("  - Low memory usage", font_size=28),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.2).to_edge(LEFT, buff=1.0).to_edge(UP, buff=4)
        
        xorshift_disadvantages = VGroup(
            Text("Disadvantages:", font_size=28, weight=BOLD),
            Text("  - No cryptographic security", font_size=28),
            Text("  - Statistical weaknesses", font_size=28),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.2).to_edge(LEFT, buff=7.0).to_edge(UP, buff=4)
        
        self.play(Write(xorshift), shift=UP)
        self.wait(1)
        self.play(Write(xorshift_advantages), shift=UP)
        self.wait(0.5)
        self.play(Write(xorshift_disadvantages), shift=UP)
        self.wait(2)
        self.play(
            FadeOut(xorshift),
            FadeOut(xorshift_advantages),
            FadeOut(xorshift_disadvantages),
        )
        
        xorshift_how_to = VGroup(
            Text("How does it work", font_size=32, weight=BOLD),
            Text("A Xorshift algorithm uses an internal state.", font_size=28),
            Text("Bitwise XOR and shift operations on this state ", font_size=28),
            Text("generate a new random number", font_size=28),
            Text("and update the state for the next round.", font_size=28),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.2).to_edge(LEFT, buff=1.0).to_edge(UP, buff=1)
        
        xorshift_sequence = VGroup(
            Text("Example of Xorshift sequence with starting state y:", font_size=28, weight=BOLD),
            Text("y = y ^ (y << 5)", font_size=28),
            Text("y = y ^ (y >> 3)", font_size=28),
            Text("y = y ^ (y << 4)", font_size=28),
            Text("The result becomes the new random number and the new state", font_size=28),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.2).to_edge(LEFT, buff=1.0).to_edge(UP, buff=4.5)
        
        self.play(Write(xorshift_how_to), shift=UP)
        self.wait(1)
        self.play(Write(xorshift_sequence), shift=UP)
        self.wait(3)
        self.play(
            FadeOut(xorshift_how_to),
            FadeOut(xorshift_sequence),
        )
    
    def xorshift(self):
        # --- Initial Setup ---
        # Using a 4-bit version for a clearer, faster visualization
        initial_seed = 123
        state = initial_seed
        
        # Xorshift parameters for 4-bit
        shift_a, shift_b, shift_c = 5, 3, 4
        mask = 0xFF # Use a 8-bit mask 

        # --- Create Register Display ---
        def create_register_display(value, label_text):
            binary_str = f"{value:08b}"
            squares = VGroup(*[Square(side_length=0.7) for _ in range(8)]).arrange(RIGHT, buff=0.1)
            bits = VGroup(*[Text(bit, font_size=36) for bit in binary_str])
            for i, bit in enumerate(bits):
                bit.move_to(squares[i].get_center())
            
            group = VGroup(squares, bits)
            label = Text(label_text, font_size=28).next_to(group, LEFT, buff=0.3)
            return VGroup(group, label)

        xorshift_text = Text("Xorshift Algorithm", font_size=36).to_edge(LEFT, buff=5).to_edge(UP, buff=0.4)
        # xorshift_title = VGroup(xorshift_text)
        self.play(Write(xorshift_text))
        self.wait(0.25)
        
        main_register_display = create_register_display(state, "State (y)")
        self.play(Create(main_register_display))
        self.wait(0.5)
        
        # --- Output Display ---
        # Moved to the top to avoid overlapping with the animation
        output_label = Text("Output:", font_size=36).to_edge(LEFT, buff=0.5).to_edge(UP, buff=7.25)
        output_text = VGroup(output_label)
        self.play(Write(output_label))

        # --- Main Animation Loop ---
        for i in range(1): # Run for 3 full cycles
            # Repositioned to keep everything on screen
            self.play(main_register_display.animate.to_edge(UP, buff=1.75).to_edge(RIGHT, buff=3), run_time=1.25)
            
            # --- Helper function for one xor-shift step ---
            def animate_step(current_state, shift_val, direction, label):
                # 1. Create displays for the operation
                original_display = create_register_display(current_state, "y")
                
                # Adjusted buffers for a more compact layout
                original_display[0].to_edge(UP, buff=3.00).to_edge(RIGHT, buff=3)
                original_display[1].to_edge(UP, buff=3.20).to_edge(RIGHT, buff=9.75)

                self.play(TransformFromCopy(main_register_display[0], original_display), run_time=1.0)
                
                # 2. Animate the shift
                if direction == 'left':
                    shifted_value = current_state << shift_val
                    shift_direction = LEFT
                else: # right
                    shifted_value = current_state >> shift_val
                    shift_direction = RIGHT
                shifted_value = shifted_value & mask
                print(f"shifted_value: {shifted_value}")

                shifted_display = create_register_display(shifted_value, label.split("= ")[1])
                shifted_display[0].to_edge(UP, buff=4.50).to_edge(RIGHT, buff=3)
                shifted_display[1].to_edge(UP, buff=4.70).to_edge(RIGHT, buff=9.75)
                self.play(TransformFromCopy(original_display, shifted_display), run_time=1.0)
                
                # 3. Perform XOR and update main register
                xor_symbol = MathTex("\\oplus", font_size=60).to_edge(UP, buff=3.90).to_edge(RIGHT, buff=5.95)
                self.play(Write(xor_symbol), run_time=1.0)
                new_state = (current_state ^ shifted_value) & mask
                
                result_display = create_register_display(new_state, label)
                result_display[0].to_edge(UP, buff=6.00).to_edge(RIGHT, buff=3)
                result_display[1].to_edge(UP, buff=6.20).to_edge(RIGHT, buff=9.75)

                equal_symbol = Text("=", font_size=60).to_edge(UP, buff=5.50).to_edge(RIGHT, buff=5.95)

                self.play(
                    FadeIn(equal_symbol),
                    TransformFromCopy(VGroup(original_display, shifted_display), result_display), 
                    run_time=1.25
                )
                self.wait(1.5)
                
                # Update main register
                self.play(
                    result_display[0].animate.move_to(main_register_display[0].get_center()), #.get_center()
                    FadeOut(main_register_display[0]),
                    FadeOut(original_display),
                    FadeOut(shifted_display), 
                    # FadeOut(shifted_display[1]), 
                    FadeOut(result_display[1]), 
                    FadeOut(xor_symbol), 
                    FadeOut(equal_symbol)
                )
                main_register_display[0] = result_display[0]
                self.wait(0.5)
                return new_state

            # --- Run the three steps of Xorshift ---
            state = animate_step(state, shift_a, 'left', f"y ^= y << {shift_a}")
            state = animate_step(state, shift_b, 'right', f"y ^= y >> {shift_b}")
            state = animate_step(state, shift_c, 'left', f"y ^= y << {shift_c}")

            # --- Show final output for the cycle ---
            final_output_text = Text(str(state) if (i==0) else f", {state}", font_size=36).next_to(output_text, RIGHT, buff=0.1)
            
            self.play(
                main_register_display.animate.move_to(ORIGIN),
                TransformFromCopy(main_register_display[0], final_output_text)
            )
            output_text.add(final_output_text)
            self.wait(1)

        self.wait(2)
        
    def construct(self):
        # self.authors()
        self.xorshift_intro()
        self.xorshift()