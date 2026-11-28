import os
from reportlab.lib.pagesizes import letter
from reportlab.lib import colors
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, PageBreak, HRFlowable
)
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.pdfgen import canvas

class NumberedCanvas(canvas.Canvas):
    def __init__(self, *args, **kwargs):
        super(NumberedCanvas, self).__init__(*args, **kwargs)
        self._saved_page_states = []

    def showPage(self):
        self._saved_page_states.append(dict(self.__dict__))
        self._startPage()

    def save(self):
        num_pages = len(self._saved_page_states)
        for state in self._saved_page_states:
            self.__dict__.update(state)
            self.draw_page_decorations(num_pages)
            canvas.Canvas.showPage(self)
        canvas.Canvas.save(self)

    def draw_page_decorations(self, page_count):
        self.saveState()
        self.setFont("Helvetica", 8.5)
        self.setFillColor(colors.HexColor("#64748b"))
        
        # Running Header on page 2
        if self._pageNumber > 1:
            self.drawString(42, 755, "Diet Tracker: A C++ Console Application for Nutrition & Calorie Monitoring — Project Summary")
            self.drawRightString(letter[0] - 42, 755, "JIIT Department of CSE")
            self.setStrokeColor(colors.HexColor("#cbd5e1"))
            self.setLineWidth(0.6)
            self.line(42, 747, letter[0] - 42, 747)
            
        # Running Footer on all pages
        text = f"Page {self._pageNumber} of {page_count}"
        self.drawRightString(letter[0] - 42, 26, text)
        self.drawString(42, 26, "Jaypee Institute of Information Technology, Noida — B.Tech 2nd Year, 1st Sem PBL (2026–2027)")
        self.setStrokeColor(colors.HexColor("#cbd5e1"))
        self.setLineWidth(0.6)
        self.line(42, 38, letter[0] - 42, 38)
        self.restoreState()

def generate_pdf():
    pdf_filename = "/Users/singhjp/Sem3/DSProject/PROJECT_SUMMARY.pdf"
    
    # Page dimensions: letter is 612 x 792 pt. With 42 pt margins, printable width is 528 pt.
    doc = SimpleDocTemplate(
        pdf_filename,
        pagesize=letter,
        leftMargin=42,
        rightMargin=42,
        topMargin=38,
        bottomMargin=38
    )

    styles = getSampleStyleSheet()

    primary_color = colors.HexColor("#0f172a") # Slate 900
    accent_color = colors.HexColor("#1e40af")  # Blue 800
    dark_gray = colors.HexColor("#334155")     # Slate 700
    card_bg = colors.HexColor("#f8fafc")       # Slate 50
    border_color = colors.HexColor("#cbd5e1")  # Slate 300

    title_style = ParagraphStyle(
        'DocTitle',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=17,
        leading=21,
        textColor=primary_color,
        spaceAfter=2
    )

    subtitle_style = ParagraphStyle(
        'DocSubtitle',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=11,
        leading=14,
        textColor=accent_color,
        spaceAfter=6
    )

    meta_style = ParagraphStyle(
        'DocMeta',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=8.5,
        leading=12,
        textColor=dark_gray
    )

    h1_style = ParagraphStyle(
        'Heading1_Custom',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=11.5,
        leading=15,
        textColor=primary_color,
        spaceBefore=7,
        spaceAfter=4
    )

    body_style = ParagraphStyle(
        'Body_Custom',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=8.5,
        leading=12,
        textColor=dark_gray,
        spaceAfter=4
    )

    bullet_style = ParagraphStyle(
        'Bullet_Custom',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=8.5,
        leading=12,
        textColor=dark_gray,
        leftIndent=12,
        firstLineIndent=-8,
        spaceAfter=3
    )

    table_header_style = ParagraphStyle(
        'TableHeader',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=8,
        leading=10.5,
        textColor=colors.white,
        alignment=1
    )

    table_cell_style = ParagraphStyle(
        'TableCell',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=7.8,
        leading=10,
        textColor=dark_gray
    )

    table_cell_bold = ParagraphStyle(
        'TableCellBold',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=7.8,
        leading=10,
        textColor=primary_color
    )

    table_cell_code = ParagraphStyle(
        'TableCellCode',
        parent=styles['Normal'],
        fontName='Courier-Bold',
        fontSize=7.5,
        leading=9.5,
        textColor=colors.HexColor("#0f766e")
    )

    story = []

    # ==================== PAGE 1 ====================

    # Title & Metadata
    story.append(Paragraph("JAYPEE INSTITUTE OF INFORMATION TECHNOLOGY, NOIDA", ParagraphStyle('InstTitle', fontName='Helvetica-Bold', fontSize=9, textColor=colors.HexColor("#64748b"), leading=11)))
    story.append(Paragraph("Department of Computer Science & Engineering", ParagraphStyle('InstSub', fontName='Helvetica', fontSize=8, textColor=colors.HexColor("#94a3b8"), leading=10, spaceAfter=4)))
    story.append(Paragraph("Diet Tracker: Project Summary", title_style))
    story.append(Paragraph("A C++ Console Application for Nutrition & Calorie Monitoring", subtitle_style))
    story.append(HRFlowable(width="100%", thickness=1.2, color=accent_color, spaceBefore=1, spaceAfter=6))

    # Meta Info Table
    meta_data = [
        [
            Paragraph("<b>Academic Year:</b> 2026 – 2027<br/><b>Program:</b> B.Tech CSE (2nd Year, 1st Sem)<br/><b>Project Guide:</b> Dr Shruti Pal", meta_style),
            Paragraph("<b>Team Members (Batch F11):</b><br/>"
                      "1. Arush Seth (992501030064)&nbsp;&nbsp;&nbsp;&nbsp;2. Anshul Rastogi (992501030065)<br/>"
                      "3. Bhavishya Sharma (992501030075)&nbsp;&nbsp;4. Nikunj Agrawal (992501030080)", meta_style)
        ]
    ]
    meta_table = Table(meta_data, colWidths=[240, 288])
    meta_table.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,-1), card_bg),
        ('BOX', (0,0), (-1,-1), 0.8, border_color),
        ('VALIGN', (0,0), (-1,-1), 'TOP'),
        ('TOPPADDING', (0,0), (-1,-1), 5),
        ('BOTTOMPADDING', (0,0), (-1,-1), 5),
        ('LEFTPADDING', (0,0), (-1,-1), 8),
        ('RIGHTPADDING', (0,0), (-1,-1), 8),
    ]))
    story.append(meta_table)
    story.append(Spacer(1, 4))

    # Section 1: Overview
    story.append(Paragraph("1. Executive Overview & Problem Statement", h1_style))
    story.append(Paragraph(
        "University students and working individuals frequently struggle with nutritional balance due to tight schedules, "
        "reliance on convenience meals, and tedious manual calorie estimation. <b>Diet Tracker</b> is a high-performance, "
        "modular console application engineered in modern C++ (C++17) that automates dietary tracking. It calculates clinical daily "
        "energy expenditure via the validated <b>Mifflin-St Jeor equation</b> (BMR & TDEE) and synthesizes <b>all 10 core Data Structures & Algorithms</b> "
        "into a complete, practical health informatics application.",
        body_style
    ))
    story.append(Spacer(1, 3))

    # Section 2: Complete 10 DSA Topics Table (fits cleanly on Page 1)
    story.append(Paragraph("2. Complete 10-Topic Data Structures & Algorithms (DSA) Matrix", h1_style))

    dsa_table_data = [
        [
            Paragraph("S.No.", table_header_style),
            Paragraph("Core Feature", table_header_style),
            Paragraph("Data Structure", table_header_style),
            Paragraph("Practical Role in Diet Tracker", table_header_style),
            Paragraph("Complexity", table_header_style)
        ],
        [
            Paragraph("1", table_cell_style),
            Paragraph("Food Database", table_cell_bold),
            Paragraph("Array / Vector", table_cell_style),
            Paragraph("Stores and indexes all food records (Solid Foods & Beverages).", table_cell_style),
            Paragraph("Access: <b>O(1)</b>", table_cell_code)
        ],
        [
            Paragraph("2", table_cell_style),
            Paragraph("Meal Logging", table_cell_bold),
            Paragraph("Singly Linked List", table_cell_style),
            Paragraph("Dynamic meal entries with tail-pointer insertion and node deletion.", table_cell_style),
            Paragraph("Insert: <b>O(1)</b><br/>Delete: <b>O(n)</b>", table_cell_code)
        ],
        [
            Paragraph("3", table_cell_style),
            Paragraph("Undo Operation", table_cell_bold),
            Paragraph("Stack (LIFO)", table_cell_style),
            Paragraph("Reverses accidental meal logging or deletion with single-step undo.", table_cell_style),
            Paragraph("Push/Pop: <b>O(1)</b>", table_cell_code)
        ],
        [
            Paragraph("4", table_cell_style),
            Paragraph("Meal Reminders", table_cell_bold),
            Paragraph("Queue (FIFO)", table_cell_style),
            Paragraph("Schedules and dispatches daily eating interval alerts in order.", table_cell_style),
            Paragraph("Enq/Deq: <b>O(1)</b>", table_cell_code)
        ],
        [
            Paragraph("5", table_cell_style),
            Paragraph("Fast Search", table_cell_bold),
            Paragraph("Hash Table", table_cell_style),
            Paragraph("Constant-time food lookup using djb2 string hashing and separate chaining.", table_cell_style),
            Paragraph("Average: <b>O(1)</b><br/>Worst: <b>O(n)</b>", table_cell_code)
        ],
        [
            Paragraph("6", table_cell_style),
            Paragraph("Organised Catalog", table_cell_bold),
            Paragraph("Binary Search Tree", table_cell_style),
            Paragraph("Hierarchical ordering, 3-case node deletion, and in-order alphabetical display.", table_cell_style),
            Paragraph("Search: <b>O(log n)</b><br/>In-Order: <b>O(n)</b>", table_cell_code)
        ],
        [
            Paragraph("7", table_cell_style),
            Paragraph("Recommendations", table_cell_bold),
            Paragraph("Heap / Priority Queue", table_cell_style),
            Paragraph("Max-Heap (Top-K protein foods) & Min-Heap (Top-K low-calorie foods).", table_cell_style),
            Paragraph("Extract: <b>O(k log n)</b>", table_cell_code)
        ],
        [
            Paragraph("8", table_cell_style),
            Paragraph("Food Searching", table_cell_bold),
            Paragraph("Linear & Binary Search", table_cell_style),
            Paragraph("Sequential unsorted search vs divide-and-conquer binary search.", table_cell_style),
            Paragraph("Linear: <b>O(n)</b><br/>Binary: <b>O(log n)</b>", table_cell_code)
        ],
        [
            Paragraph("9", table_cell_style),
            Paragraph("Food Sorting", table_cell_bold),
            Paragraph("Bubble, Selection, Insert", table_cell_style),
            Paragraph("Calorie ranking (Bubble with early exit), Protein (Selection), Carbs (Insertion).", table_cell_style),
            Paragraph("Bubble: <b>O(n)</b> best<br/>Worst: <b>O(n²)</b>", table_cell_code)
        ],
        [
            Paragraph("10", table_cell_style),
            Paragraph("Data Persistence", table_cell_bold),
            Paragraph("File Handling", table_cell_style),
            Paragraph("Pipe-delimited fstream serialization preventing whitespace bugs.", table_cell_style),
            Paragraph("I/O: <b>O(n)</b>", table_cell_code)
        ]
    ]

    dsa_table = Table(dsa_table_data, colWidths=[26, 90, 102, 222, 88])
    dsa_table.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,0), accent_color),
        ('ALIGN', (0,0), (0,-1), 'CENTER'),
        ('VALIGN', (0,0), (-1,-1), 'MIDDLE'),
        ('BOX', (0,0), (-1,-1), 0.8, border_color),
        ('INNERGRID', (0,0), (-1,-1), 0.5, border_color),
        ('TOPPADDING', (0,0), (-1,-1), 3),
        ('BOTTOMPADDING', (0,0), (-1,-1), 3),
        ('ROWBACKGROUNDS', (0,1), (-1,-1), [colors.white, card_bg])
    ]))
    story.append(dsa_table)

    # Force page break so Page 1 contains Title + Meta + Overview + Complete DSA Table
    story.append(PageBreak())

    # ==================== PAGE 2 ====================

    # Section 3: OOP Architecture
    story.append(Paragraph("3. Object-Oriented Programming (OOP) Architecture", h1_style))
    story.append(Paragraph("• <b>Encapsulation:</b> Private/protected member data (calories, protein, carbs, fat) guarded by strictly validated public getters and setters.", bullet_style))
    story.append(Paragraph("• <b>Inheritance:</b> Base class <code>FoodItem</code> specialized into derived classes <code>Beverage</code> (adds <code>volumeML</code>) and <code>SolidFood</code> (adds <code>weightG</code>).", bullet_style))
    story.append(Paragraph("• <b>Dynamic Polymorphism:</b> Virtual functions <code>display()</code> and <code>getCategory()</code> resolve dynamically via base class pointers (<code>FoodItem*</code>) and references.", bullet_style))
    story.append(Paragraph("• <b>Operator Overloading:</b> <code>operator+</code> and <code>operator+=</code> enable intuitive cumulative summation across food items and logged meals.", bullet_style))
    story.append(Paragraph("• <b>Constructors & Destructors (RAII):</b> Manual pointer management ensures that linked lists, stacks, queues, hash tables, and trees automatically free all heap nodes upon exit with zero memory leaks.", bullet_style))
    story.append(Paragraph("• <b>Namespace Standardization:</b> Strict code standard enforcing <code>using namespace std;</code> across all modules (zero <code>std::</code> prefixes).", bullet_style))
    story.append(Spacer(1, 5))

    # Section 4: Metabolic Science Engine
    story.append(Paragraph("4. Metabolic Energy Balance Engine", h1_style))
    story.append(Paragraph(
        "<b>Basal Metabolic Rate (Mifflin-St Jeor Equation):</b><br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;• <i>Male:</i> BMR = 10 × weight(kg) + 6.25 × height(cm) - 5 × age + 5<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;• <i>Female:</i> BMR = 10 × weight(kg) + 6.25 × height(cm) - 5 × age - 161<br/>"
        "<b>Total Daily Energy Expenditure (TDEE):</b> TDEE = BMR × Activity Multiplier (1.200 Sedentary to 1.725 Very Active).<br/>"
        "<b>Goal Feedback:</b> Adjusts caloric intake for weight maintenance (TDEE), fat loss (-400 kcal deficit), "
        "or muscle gain (+300 kcal surplus), accompanied by real-time ASCII progress meters.",
        body_style
    ))
    story.append(Spacer(1, 5))

    # Section 5: Verification & Testing
    story.append(Paragraph("5. Quality Assurance & Automated Verification Results", h1_style))
    story.append(Paragraph(
        "An automated regression test suite (<code>test/test_runner.cpp</code>) executes <b>71 comprehensive tests</b> "
        "covering all 10 modules: Polymorphic dispatch, BMR/TDEE formulas, linked list boundary insertions/deletions, "
        "Stack LIFO undos, Queue FIFO order, Hash Table collision chains, BST 3-case node deletion, and Heap extract operations.<br/>"
        "<b>Verification Status: 71 / 71 Unit Tests Passed Successfully (100% Pass Rate, Zero Memory Leaks).</b>",
        body_style
    ))
    story.append(Spacer(1, 5))

    # Section 6: Menu & Build Commands
    story.append(Paragraph("6. Interactive Menu Walkthrough & Quickstart Commands", h1_style))

    menu_summary = (
        "<b>Main Menu Options:</b> [1] View / Update Profile &nbsp;|&nbsp; [2] Add Food &nbsp;|&nbsp; [3] Log Meal &nbsp;|&nbsp; [4] View / Delete Logged Meals<br/>"
        "[5] Undo Last Action &nbsp;|&nbsp; [6] Daily Nutrition Summary &nbsp;|&nbsp; [7] Meal Reminders &nbsp;|&nbsp; [8] Quick Food Search<br/>"
        "[9] Browse Food Catalog &nbsp;|&nbsp; [10] Dietary Recommendations &nbsp;|&nbsp; [11] Nutritional Reports &nbsp;|&nbsp; [12] Search Foods & Meal Log &nbsp;|&nbsp; [13] Save & Exit"
    )
    story.append(Paragraph(menu_summary, body_style))
    story.append(Spacer(1, 3))

    cmd_data = [
        [
            Paragraph("<b>Action</b>", table_header_style),
            Paragraph("<b>Shell Command</b>", table_header_style),
            Paragraph("<b>Operational Description</b>", table_header_style)
        ],
        [
            Paragraph("Run Tests", table_cell_bold),
            Paragraph("<code>make test</code>", table_cell_code),
            Paragraph("Compiles and runs all 71 automated regression unit tests with formatted pass/fail metrics.", table_cell_style)
        ],
        [
            Paragraph("Launch Application", table_cell_bold),
            Paragraph("<code>make run</code>", table_cell_code),
            Paragraph("Builds the binary and launches the interactive 13-option console application.", table_cell_style)
        ],
        [
            Paragraph("Clean Build", table_cell_bold),
            Paragraph("<code>make clean</code>", table_cell_code),
            Paragraph("Removes compiled object files (*.o) and binaries (bin/diet_tracker, bin/test_runner).", table_cell_style)
        ]
    ]
    cmd_table = Table(cmd_data, colWidths=[90, 110, 328])
    cmd_table.setStyle(TableStyle([
        ('BACKGROUND', (0,0), (-1,0), colors.HexColor("#334155")),
        ('VALIGN', (0,0), (-1,-1), 'MIDDLE'),
        ('BOX', (0,0), (-1,-1), 0.8, border_color),
        ('INNERGRID', (0,0), (-1,-1), 0.5, border_color),
        ('TOPPADDING', (0,0), (-1,-1), 4),
        ('BOTTOMPADDING', (0,0), (-1,-1), 4),
        ('ROWBACKGROUNDS', (0,1), (-1,-1), [colors.white, card_bg])
    ]))
    story.append(cmd_table)

    # Build document
    doc.build(story, canvasmaker=NumberedCanvas)
    print("PDF generated successfully at:", pdf_filename)

if __name__ == '__main__':
    generate_pdf()
