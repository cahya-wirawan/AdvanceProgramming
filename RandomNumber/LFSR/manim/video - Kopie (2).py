from manim import *

# ---- speed scaler ----
SPEED = 2.0
def rt(t): return t * SPEED

# ---- helpers ----
def lfsr_step(state_bits, tap_idx):
    out = state_bits[-1]                 # rightmost = output
    fb = 0
    for i in tap_idx:
        fb ^= state_bits[i]
    next_state = [fb] + state_bits[:-1]  # shift right, feedback to left
    return out, next_state, fb

# ---- scene ----
class LfsrAnimation(Scene):
    def construct(self):
        # Params
        n = 4
        TAP_COLOR = YELLOW
        tap_idx = [2, 3]            # two rightmost bits as taps
        seed = [1, 0, 0, 1]         # 1001

        # Layout
        side = 0.55
        gapx = 0.12
        row_gap = 0.85
        top_y = 1.8
        x0 = -(1.5*side + 1.5*gapx)
        xs = [x0 + i*(side+gapx) for i in range(4)]
        ys = [top_y - i*row_gap for i in range(5)]
        out_x = xs[-1] + 1.25

        # Titel
        title = Text("Linear Feedback Shift Register (n = 4)", font_size=28)
        title.to_edge(UP, buff=0.35)
        self.play(FadeIn(title, run_time=rt(0.8)))

        # Output-Header und Taps-Legende: sofort sichtbar
        out_head_y = ys[0] + 0.65
        out_head = Text("Output", font_size=22).move_to([out_x, out_head_y, 0])
        tap_legend = Text("Taps", font_size=22, color=TAP_COLOR)
        tap_legend.move_to([config.frame_x_radius*0.8, out_head_y, 0])
        self.add(out_head, tap_legend)

        # Builder
        def build_row_boxes(y):
            return VGroup(*[Square(side, stroke_width=2).move_to([xs[i], y, 0]) for i in range(4)])

        def build_row_texts(bits, y):
            return VGroup(*[Text(str(bits[i]), font_size=24).move_to([xs[i], y, 0]) for i in range(4)])

        def empty_texts_like(y):
            return VGroup(*[Text("", font_size=24).move_to([xs[i], y, 0]) for i in range(4)])

        def out_token(bit, y):
            return Text(f"→ {bit}", font_size=22).move_to([out_x, y, 0])

        def add_tap_highlights(boxes, opacity=0.95):
            hl = VGroup(*[SurroundingRectangle(boxes[i], color=TAP_COLOR, buff=0.035) for i in tap_idx])
            for r in hl:
                r.set_stroke(TAP_COLOR, width=2, opacity=opacity)
            self.add(hl)  # sofort sichtbar, keine Animation
            return hl

        # Row 1: Seed
        row1_boxes = build_row_boxes(ys[0])
        self.play(Create(row1_boxes, run_time=rt(0.8)))
        row1_texts = build_row_texts(seed, ys[0])
        placeholders1 = empty_texts_like(ys[0])
        self.play(FadeIn(placeholders1, run_time=rt(0.4)))
        self.play(*[Transform(placeholders1[i], row1_texts[i]) for i in range(4)], run_time=rt(0.9))
        add_tap_highlights(row1_boxes, opacity=0.95)
        self.wait(rt(0.8))

        # Schritt 1: SHIFT -> OUTPUT -> FEEDBACK
        out1, state2, fb1 = lfsr_step(seed, tap_idx)

        # Row 2
        row2_boxes = build_row_boxes(ys[1])
        self.play(Create(row2_boxes, run_time=rt(0.9)))
        add_tap_highlights(row2_boxes, opacity=0.9)
        row2_texts = empty_texts_like(ys[1])
        self.play(FadeIn(row2_texts, run_time=rt(0.6)))

        # SHIFT: drei linken Bits 0..2 nach 1..3
        movers = VGroup(*[row1_texts[i].copy() for i in range(3)])
        targets = [row2_boxes[i+1].get_center() for i in range(3)]
        self.play(*[movers[i].animate.move_to(targets[i]) for i in range(3)], run_time=rt(1.1))
        for i in range(3):
            row2_texts[i+1].become(Text(str(seed[i]), font_size=24).move_to(targets[i]))
        self.play(*[FadeOut(m) for m in movers], run_time=rt(0.35))

        # OUTPUT von Zeile 1
        self.play(FadeIn(out_token(out1, ys[0]), run_time=rt(0.6)))

        # FEEDBACK: eckig, Start kurz NACH dem ⊕
        reg_left  = row1_boxes.get_left()[0]
        reg_top   = row1_boxes.get_top()[1]
        elbow_y   = reg_top + 0.45
        xor_x     = 0.5*(xs[2] + xs[3])
        xor_node  = Text("⊕", font_size=26, color=TAP_COLOR).move_to([xor_x, elbow_y, 0])

        up_arrows = VGroup(
            Arrow(row1_boxes[tap_idx[0]].get_top(), [xs[tap_idx[0]], elbow_y, 0], buff=0.04, stroke_color=TAP_COLOR),
            Arrow(row1_boxes[tap_idx[1]].get_top(), [xs[tap_idx[1]], elbow_y, 0], buff=0.04, stroke_color=TAP_COLOR),
        )
        start_left = xor_x - 0.22
        left_line  = Line([start_left, elbow_y, 0], [reg_left - 0.55, elbow_y, 0], stroke_color=TAP_COLOR)
        down_line  = Line([reg_left - 0.55, elbow_y, 0], [reg_left - 0.55, row2_boxes[0].get_center()[1], 0], stroke_color=TAP_COLOR)
        into_cell  = Arrow([reg_left - 0.55, row2_boxes[0].get_center()[1], 0],
                           row2_boxes[0].get_left()+LEFT*0.08, buff=0, stroke_color=TAP_COLOR)

        self.play(FadeIn(xor_node, run_time=rt(0.5)))
        self.play(Create(up_arrows, run_time=rt(0.6)))
        self.play(Create(left_line, run_time=rt(0.4)))
        self.play(Create(down_line, run_time=rt(0.4)))
        self.play(Create(into_cell, run_time=rt(0.4)))

        # Feedback links setzen
        row2_texts[0].become(Text(str(fb1), font_size=24).move_to(row2_boxes[0].get_center()))
        self.play(FadeOut(xor_node, up_arrows, left_line, down_line, into_cell, run_time=rt(0.8)))
        self.wait(rt(0.3))

        # Schritt 2: SHIFT -> OUTPUT -> FEEDBACK (langsamer)
        out2, state3, fb2 = lfsr_step(state2, tap_idx)

        row3_boxes = build_row_boxes(ys[2])
        self.play(Create(row3_boxes, run_time=rt(0.95)))
        add_tap_highlights(row3_boxes, opacity=0.9)
        row3_texts = empty_texts_like(ys[2])
        self.play(FadeIn(row3_texts, run_time=rt(0.6)))

        # SHIFT: Inhalte aus Row2 0..2 nach Row3 1..3
        movers2 = VGroup(*[row2_texts[i].copy() for i in range(3)])
        targets2 = [row3_boxes[i+1].get_center() for i in range(3)]
        self.play(*[movers2[i].animate.move_to(targets2[i]) for i in range(3)], run_time=rt(1.2))
        for i in range(3):
            row3_texts[i+1].become(Text(str(state2[i]), font_size=24).move_to(targets2[i]))
        self.play(*[FadeOut(m) for m in movers2], run_time=rt(0.4))

        # OUTPUT von Zeile 2
        self.play(FadeIn(out_token(out2, ys[1]), run_time=rt(0.7)))

        # FEEDBACK links in Row3
        row3_texts[0].become(Text(str(fb2), font_size=24).move_to(row3_boxes[0].get_center()))
        self.wait(rt(0.4))

        # Zeile 3: Output direkt (keine 4. Zeile)
        out3, _, _ = lfsr_step(state3, tap_idx)
        self.play(FadeIn(out_token(out3, ys[2]), run_time=rt(0.7)))

        # Ellipsis
        dots = Text("...", font_size=24).move_to([0, ys[3], 0])
        self.play(FadeIn(dots, run_time=rt(0.6)))

        # Letzte Zeile: zurück zu 1001
        row_last_boxes = build_row_boxes(ys[4])
        self.play(Create(row_last_boxes, run_time=rt(0.9)))
        add_tap_highlights(row_last_boxes, opacity=0.9)
        row_last_texts = build_row_texts(seed, ys[4])
        placeholders_last = empty_texts_like(ys[4])
        self.play(FadeIn(placeholders_last, run_time=rt(0.5)))
        self.play(*[Transform(placeholders_last[i], row_last_texts[i]) for i in range(4)], run_time=rt(1.0))

        note = Text("back to 1001", font_size=22, color=GREEN).next_to(row_last_boxes, RIGHT, buff=0.6)
        self.play(FadeIn(note, run_time=rt(0.6)))
        self.wait(rt(0.8))
